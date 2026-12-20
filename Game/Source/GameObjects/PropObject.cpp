#include "PropObject.h"
#include "../Scene.h"

#include <rlgl.h>

void PropObject::Initialize(Scene& scene)
{
    localBoundsMin = -size * 0.5f;
    localBoundsMax = size * 0.5f;
    if (hasCollision)
        bodyId = scene.physics.AddBox(position, rotation, size * scale * 0.5f, dynamic);
}

void PropObject::Update(Scene& scene, float)
{
    if (!dynamic || bodyId.IsInvalid())
        return;

    JPH::RVec3 bodyPosition;
    JPH::Quat bodyRotation;
    scene.physics.Bodies().GetPositionAndRotation(bodyId, bodyPosition, bodyRotation);
    position = ToGlm(bodyPosition);
    rotation = ToGlm(bodyRotation);
}

void PropObject::Draw(Scene&)
{
    rlPushMatrix();
    rlMultMatrixf(glm::value_ptr(GetTransform()));
    DrawCube({ 0.0f, 0.0f, 0.0f }, size.x, size.y, size.z, color);
    DrawCubeWires({ 0.0f, 0.0f, 0.0f }, size.x, size.y, size.z, { 40, 26, 16, 255 });
    rlPopMatrix();
}

void PropObject::Shutdown(Scene& scene)
{
    scene.physics.RemoveBody(bodyId);
    bodyId = JPH::BodyID();
}
