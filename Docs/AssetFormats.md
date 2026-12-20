# Formatos de Assets Processados

Gerados por `Tools/AssetCooker.py` em `Build/Cooked/`, preservando o caminho relativo de `Game/Assets/`. Todos os inteiros e floats são little-endian.

O jogo nunca carrega FBX/OBJ/glTF diretamente.

## Regras por tipo

| Origem | Saída | Processamento |
|---|---|---|
| `.png .jpg .jpeg .tga .bmp .psd .tif` | `.tex` | RGB ou RGBA (alfa removido se for todo opaco), redimensionado pelo limite da categoria, comprimido em QOI |
| imagens em `UI/` | mesma extensão | cópia exata (interface não é redimensionada) |
| `.fbx .obj .gltf .glb .dae` | `.mesh` | triangulado, normais suaves, vértices unificados, transformações dos nós aplicadas |
| `.wav .ogg .mp3 .flac` | mesma extensão | cópia |
| `.ttf .otf` | mesma extensão | cópia |
| `.json .level .txt .csv` | mesma extensão | cópia |

Limite de resolução de textura (maior dimensão): Characters 2048, Environments 2048, Textures 2048, Weapons 1024, Props 1024, Animals 1024, demais 1024.

## `.tex` — textura

```text
offset  tipo      campo
0       char[4]   magic "TLDT"
4       u32       version (1)
8       u32       width
12      u32       height
16      u32       channels (3 ou 4)
20      u32       flags (bit 0 = possui alfa)
24      u32       payloadSize
28      u8[]      payload: arquivo QOI completo ("qoif" ...)
```

No runtime: ler o cabeçalho e decodificar o payload com `LoadImageFromMemory(".qoi", data + 28, payloadSize)` da raylib.

## `.mesh` — malha estática

```text
char[4]   magic "TLDM"
u32       version (1)
u32       meshCount
f32[3]    boundsMin   (AABB do arquivo inteiro)
f32[3]    boundsMax
meshCount vezes:
  u32       materialIndex
  u32       attributes   (bit 0 = normais, bit 1 = UV0)
  u32       vertexCount
  u32       indexCount   (múltiplo de 3)
  f32[3*vertexCount]     posições
  f32[3*vertexCount]     normais       (se bit 0)
  f32[2*vertexCount]     UV0           (se bit 1)
  u32[indexCount]        índices de triângulos
```

Esqueletos e animações de personagens terão formato próprio no Milestone 04; hoje o cooker exporta a geometria e avisa quantos ossos/animações foram ignorados.

## Versionamento

Cada handler do cooker tem um `VERSION`. Ao mudar um formato, incrementar a versão no cooker e no cabeçalho do arquivo: o próximo cooking incremental refaz todos os arquivos daquele tipo.
