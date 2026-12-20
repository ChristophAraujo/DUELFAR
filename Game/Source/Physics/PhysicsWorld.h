#ifndef PHYSICS_WORLD_H
#define PHYSICS_WORLD_H

#include "PhysicsLayers.h"
#include "../MathTypes.h"

#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Physics/Body/BodyID.h>
#include <Jolt/Physics/EActivation.h>

namespace JPH
{
    class TempAllocatorImpl;
    class JobSystemThreadPool;
}

// Owns one Jolt PhysicsSystem and steps it at a fixed rate.
// Each Scene owns a PhysicsWorld. Jolt's global state is created once by App via InitJolt/ShutdownJolt.
class PhysicsWorld
{
public:
    static constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;
    static constexpr int MAX_STEPS_PER_FRAME = 4;

    static void InitJolt();
    static void ShutdownJolt();

    void Initialize();
    void Shutdown();

    // Advances the simulation in fixed steps; returns how many steps were taken.
    int Step(float deltaTime);

    JPH::BodyID AddBox(const glm::vec3& position, const glm::quat& rotation, const glm::vec3& halfExtents,
                       bool dynamic, float friction = 0.6f);
    void RemoveBody(JPH::BodyID id);

    JPH::BodyInterface& Bodies() { return physicsSystem->GetBodyInterface(); }

    JPH::PhysicsSystem* physicsSystem = nullptr;

private:
    JPH::TempAllocatorImpl* tempAllocator = nullptr;
    JPH::JobSystemThreadPool* jobSystem = nullptr;
    BroadPhaseLayerMapping broadPhaseLayers;
    ObjectVsBroadPhaseFilter objectVsBroadPhaseFilter;
    ObjectLayerPairFilter objectLayerPairFilter;
    float accumulator = 0.0f;
};

#endif
