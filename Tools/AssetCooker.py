"""The Last Duel - Asset Cooker.

Walks Game/Assets/ and converts source files into the binary formats the game loads at runtime.
FBX and other model formats are never loaded by the game directly; they always pass through here.

    Tools/Cook.bat                        incremental cook into Build/Cooked/
    Tools/Cook.bat --force                recook everything
    Tools/Cook.bat --clean                delete the cooked output and the manifest
    Tools/Cook.bat --source X --output Y  custom folders

Formats are documented in Docs/AssetFormats.md. Bump a handler's VERSION when its output format
changes: that invalidates the cooked files of that type on the next incremental cook.
"""
import argparse
import hashlib
import io
import json
import os
import shutil
import struct
import sys
import time
from concurrent.futures import ProcessPoolExecutor

import numpy as np
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DEFAULT_SOURCE = os.path.join(ROOT, "Game", "Assets")
DEFAULT_OUTPUT = os.path.join(ROOT, "Build", "Cooked")
MANIFEST_NAME = ".cookmanifest.json"

TEXTURE_EXTENSIONS = {".png", ".jpg", ".jpeg", ".tga", ".bmp", ".psd", ".tif", ".tiff"}
MODEL_EXTENSIONS = {".fbx", ".obj", ".gltf", ".glb", ".dae"}
AUDIO_EXTENSIONS = {".wav", ".ogg", ".mp3", ".flac"}
FONT_EXTENSIONS = {".ttf", ".otf"}
DATA_EXTENSIONS = {".json", ".level", ".txt", ".csv"}
IGNORED_FILES = {".gitkeep", "thumbs.db", ".ds_store", "desktop.ini"}
# Read by the importer of another file (glTF buffers); they invalidate that file instead of cooking alone.
COMPANION_EXTENSIONS = {".bin"}

# Largest texture dimension per top-level asset folder: resolution follows importance and view distance.
TEXTURE_MAX_SIZE = {
    "Characters": 2048,
    "Weapons": 1024,
    "Environments": 2048,
    "Props": 1024,
    "Animals": 1024,
    "Textures": 2048,
}
DEFAULT_TEXTURE_MAX_SIZE = 1024

TEXTURE_MAGIC = b"TLDT"
TEXTURE_VERSION = 1
TEXTURE_FLAG_ALPHA = 1 << 0

MESH_MAGIC = b"TLDM"
MESH_VERSION = 1
MESH_ATTR_NORMALS = 1 << 0
MESH_ATTR_UV0 = 1 << 1


def category_of(rel_path):
    parts = rel_path.replace("\\", "/").split("/")
    return parts[0] if len(parts) > 1 else ""


# --- Handlers -------------------------------------------------------------------------------------
# Each handler takes (source_path, rel_path, output_root) and returns (list of output rel paths, notes).

def cook_texture(src, rel, out_root):
    """Image -> .tex (TLDT header + QOI payload), downscaled to the category limit."""
    category = category_of(rel)
    if category == "UI":
        # Interface images keep their exact pixels and format.
        return copy_file(src, rel, out_root)

    image = Image.open(src)
    has_alpha = image.mode in ("RGBA", "LA", "PA") or (image.mode == "P" and "transparency" in image.info)
    image = image.convert("RGBA" if has_alpha else "RGB")
    if has_alpha and np.asarray(image)[:, :, 3].min() == 255:
        has_alpha = False
        image = image.convert("RGB")

    notes = []
    max_size = TEXTURE_MAX_SIZE.get(category, DEFAULT_TEXTURE_MAX_SIZE)
    if max(image.size) > max_size:
        scale = max_size / max(image.size)
        new_size = (max(1, round(image.width * scale)), max(1, round(image.height * scale)))
        notes.append(f"{image.width}x{image.height} -> {new_size[0]}x{new_size[1]}")
        image = image.resize(new_size, Image.LANCZOS)

    payload = io.BytesIO()
    image.save(payload, format="QOI")
    data = payload.getvalue()

    out_rel = os.path.splitext(rel)[0] + ".tex"
    out_path = os.path.join(out_root, out_rel)
    os.makedirs(os.path.dirname(out_path), exist_ok=True)
    with open(out_path, "wb") as f:
        f.write(struct.pack("<4s6I", TEXTURE_MAGIC, TEXTURE_VERSION, image.width, image.height,
                            4 if has_alpha else 3, TEXTURE_FLAG_ALPHA if has_alpha else 0, len(data)))
        f.write(data)
    return [out_rel], notes


cook_texture.VERSION = 1


def cook_model(src, rel, out_root):
    """Model -> .mesh: triangulated static geometry with node transforms baked in."""
    from assimpcy import aiImportFile, aiPostProcessSteps as pp

    # Node transforms are baked by walking the hierarchy here instead of aiProcess_PreTransformVertices,
    # which would also discard the bones and animations we need to report (and cook in Milestone 04).
    flags = (pp.aiProcess_Triangulate | pp.aiProcess_GenSmoothNormals | pp.aiProcess_JoinIdenticalVertices
             | pp.aiProcess_ImproveCacheLocality | pp.aiProcess_SortByPType | pp.aiProcess_FindInvalidData
             | pp.aiProcess_ValidateDataStructure)
    scene = aiImportFile(src, flags)
    if scene is None or not scene.HasMeshes:
        raise RuntimeError("no meshes found")

    meshes = []
    bounds_min = np.full(3, np.inf, dtype=np.float32)
    bounds_max = np.full(3, -np.inf, dtype=np.float32)

    def emit(mesh, transform):
        nonlocal bounds_min, bounds_max
        faces = np.asarray(mesh.mFaces)
        if faces.ndim != 2 or faces.shape[1] != 3:
            return  # points/lines are not rendered
        positions = np.asarray(mesh.mVertices, dtype=np.float64)
        positions = positions @ transform[:3, :3].T + transform[:3, 3]
        attributes = 0
        normals = None
        uvs = None
        if mesh.HasNormals:
            normal_matrix = np.linalg.inv(transform[:3, :3]).T
            normals = np.asarray(mesh.mNormals, dtype=np.float64) @ normal_matrix.T
            lengths = np.linalg.norm(normals, axis=1, keepdims=True)
            normals = normals / np.where(lengths > 0.0, lengths, 1.0)
            attributes |= MESH_ATTR_NORMALS
        if mesh.mTextureCoords and mesh.mTextureCoords[0] is not None:
            uvs = np.asarray(mesh.mTextureCoords[0])[:, :2]
            attributes |= MESH_ATTR_UV0
        bounds_min = np.minimum(bounds_min, positions.min(axis=0))
        bounds_max = np.maximum(bounds_max, positions.max(axis=0))
        meshes.append((mesh.mMaterialIndex, attributes, positions, normals, uvs, faces.ravel()))

    def walk(node, parent_transform):
        transform = parent_transform @ np.asarray(node.mTransformation, dtype=np.float64)
        for mesh_index in node.mMeshes:
            emit(scene.mMeshes[mesh_index], transform)
        for child in node.mChildren:
            walk(child, transform)

    walk(scene.mRootNode, np.identity(4))
    if not meshes:
        raise RuntimeError("no triangle meshes found")

    out_rel = os.path.splitext(rel)[0] + ".mesh"
    out_path = os.path.join(out_root, out_rel)
    os.makedirs(os.path.dirname(out_path), exist_ok=True)
    with open(out_path, "wb") as f:
        f.write(struct.pack("<4sII", MESH_MAGIC, MESH_VERSION, len(meshes)))
        f.write(bounds_min.astype("<f4").tobytes())
        f.write(bounds_max.astype("<f4").tobytes())
        for material, attributes, positions, normals, uvs, indices in meshes:
            f.write(struct.pack("<4I", material, attributes, len(positions), len(indices)))
            f.write(positions.astype("<f4").tobytes())
            if normals is not None:
                f.write(normals.astype("<f4").tobytes())
            if uvs is not None:
                f.write(uvs.astype("<f4").tobytes())
            f.write(indices.astype("<u4").tobytes())

    notes = [f"{len(meshes)} meshes, {sum(len(m[2]) for m in meshes)} vertices"]
    bone_count = max((mesh.mNumBones for mesh in scene.mMeshes), default=0)
    if bone_count or scene.mNumAnimations:
        # Skinned characters and animation clips get their own format in Milestone 04.
        notes.append(f"skeleton {bone_count} bones / {scene.mNumAnimations} animations pending (Milestone 04)")
    return [out_rel], notes


cook_model.VERSION = 2


def copy_file(src, rel, out_root):
    out_path = os.path.join(out_root, rel)
    os.makedirs(os.path.dirname(out_path), exist_ok=True)
    shutil.copyfile(src, out_path)
    return [rel], []


copy_file.VERSION = 1


def companions_of(src):
    """Files next to src that its importer also reads (same stem, companion extension)."""
    stem = os.path.splitext(src)[0]
    return [stem + ext for ext in sorted(COMPANION_EXTENSIONS) if os.path.exists(stem + ext)]


def source_signature(src):
    """(size, mtime) over the file and its companions, for the cheap up-to-date check."""
    size, mtime = 0, 0
    for path in [src] + companions_of(src):
        stat = os.stat(path)
        size += stat.st_size
        mtime = max(mtime, stat.st_mtime_ns)
    return size, mtime


def source_hash(src):
    h = hashlib.sha1()
    for path in [src] + companions_of(src):
        h.update(file_hash(path).encode())
    return h.hexdigest()


def handler_for(rel_path):
    ext = os.path.splitext(rel_path)[1].lower()
    if ext in TEXTURE_EXTENSIONS:
        return cook_texture
    if ext in MODEL_EXTENSIONS:
        return cook_model
    if ext in AUDIO_EXTENSIONS or ext in FONT_EXTENSIONS or ext in DATA_EXTENSIONS:
        return copy_file
    return None


# --- Incremental cooking --------------------------------------------------------------------------

def file_hash(path):
    h = hashlib.sha1()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def load_manifest(out_root):
    path = os.path.join(out_root, MANIFEST_NAME)
    if os.path.exists(path):
        try:
            with open(path, "r", encoding="utf-8") as f:
                return json.load(f)
        except (OSError, json.JSONDecodeError):
            print("warning: manifest unreadable, recooking everything")
    return {}


def save_manifest(out_root, manifest):
    path = os.path.join(out_root, MANIFEST_NAME)
    tmp = path + ".tmp"
    with open(tmp, "w", encoding="utf-8") as f:
        json.dump(manifest, f, indent=1, sort_keys=True)
    os.replace(tmp, path)


def remove_outputs(out_root, outputs):
    for rel in outputs:
        path = os.path.join(out_root, rel)
        if os.path.exists(path):
            os.remove(path)


def cook_job(job):
    """Runs in a worker process."""
    rel, src, out_root = job
    handler = handler_for(rel)
    start = time.perf_counter()
    try:
        outputs, notes = handler(src, rel, out_root)
        return rel, outputs, notes, None, time.perf_counter() - start
    except Exception as e:  # report and keep cooking the rest
        return rel, [], [], f"{type(e).__name__}: {e}", time.perf_counter() - start


def scan_sources(src_root):
    sources = {}
    for dirpath, _, files in os.walk(src_root):
        for name in files:
            if name.lower() in IGNORED_FILES or os.path.splitext(name)[1].lower() in COMPANION_EXTENSIONS:
                continue
            path = os.path.join(dirpath, name)
            rel = os.path.relpath(path, src_root).replace("\\", "/")
            sources[rel] = path
    return sources


def cook(src_root, out_root, force, jobs):
    os.makedirs(out_root, exist_ok=True)
    manifest = {} if force else load_manifest(out_root)
    sources = scan_sources(src_root)

    # Sources that disappeared: delete what they produced.
    for rel in sorted(set(manifest) - set(sources)):
        remove_outputs(out_root, manifest[rel]["outputs"])
        del manifest[rel]
        print(f"  removed   {rel}")

    pending = []
    skipped_unknown = []
    up_to_date = 0
    for rel, src in sorted(sources.items()):
        handler = handler_for(rel)
        if handler is None:
            skipped_unknown.append(rel)
            continue
        size, mtime = source_signature(src)
        entry = manifest.get(rel)
        handler_key = f"{handler.__name__}:{handler.VERSION}"
        outputs_exist = entry is not None and all(os.path.exists(os.path.join(out_root, o)) for o in entry["outputs"])
        if entry and outputs_exist and entry["handler"] == handler_key:
            if entry["size"] == size and entry["mtime"] == mtime:
                up_to_date += 1
                continue
            # Touched but identical content (e.g. checkout): refresh the timestamp only.
            if source_hash(src) == entry["sha1"]:
                entry["size"] = size
                entry["mtime"] = mtime
                up_to_date += 1
                continue
        pending.append((rel, src, out_root))

    errors = 0
    if pending:
        workers = max(1, min(jobs, len(pending)))
        if workers == 1:
            results = map(cook_job, pending)
        else:
            pool = ProcessPoolExecutor(max_workers=workers)
            results = pool.map(cook_job, pending)
        for rel, outputs, notes, error, seconds in results:
            src = sources[rel]
            if error:
                errors += 1
                print(f"  FAILED    {rel}: {error}")
                continue
            old = manifest.get(rel)
            if old:
                remove_outputs(out_root, [o for o in old["outputs"] if o not in outputs])
            size, mtime = source_signature(src)
            handler = handler_for(rel)
            manifest[rel] = {
                "handler": f"{handler.__name__}:{handler.VERSION}",
                "size": size,
                "mtime": mtime,
                "sha1": source_hash(src),
                "outputs": outputs,
            }
            suffix = f" ({'; '.join(notes)})" if notes else ""
            print(f"  cooked    {rel} -> {', '.join(outputs)} [{seconds:.2f}s]{suffix}")
        if workers > 1:
            pool.shutdown()

    for rel in skipped_unknown:
        print(f"  skipped   {rel} (unknown type)")

    save_manifest(out_root, manifest)
    print(f"Cooked {len(pending) - errors}, up to date {up_to_date}, failed {errors}, "
          f"unknown {len(skipped_unknown)} -> {out_root}")
    return errors == 0


def main():
    parser = argparse.ArgumentParser(description="The Last Duel asset cooker")
    parser.add_argument("--source", default=DEFAULT_SOURCE, help="source assets folder (default Game/Assets)")
    parser.add_argument("--output", default=DEFAULT_OUTPUT, help="cooked output folder (default Build/Cooked)")
    parser.add_argument("--force", action="store_true", help="ignore the manifest and recook everything")
    parser.add_argument("--clean", action="store_true", help="delete the cooked output and exit")
    parser.add_argument("--jobs", type=int, default=os.cpu_count() or 1, help="parallel worker processes")
    args = parser.parse_args()

    src_root = os.path.abspath(args.source)
    out_root = os.path.abspath(args.output)

    if args.clean:
        if os.path.isdir(out_root):
            shutil.rmtree(out_root)
        print(f"Cleaned {out_root}")
        return 0

    if not os.path.isdir(src_root):
        print(f"error: source folder not found: {src_root}")
        return 1

    print(f"Cooking {src_root}")
    start = time.perf_counter()
    ok = cook(src_root, out_root, args.force, args.jobs)
    print(f"Done in {time.perf_counter() - start:.2f}s")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
