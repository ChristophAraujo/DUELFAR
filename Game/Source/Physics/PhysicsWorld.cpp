#include "PhysicsWorld.h"

#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>

#include <cstdarg>
#include <cstdio>
#include <thread>

static void JoltTrace(const char* format, ...)
{
    char buffer[1024];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    TraceLog(LOG_INFO, "JOLT: %s", buffer);
}

#ifdef JPH_ENABLE_ASSERTS
static bool JoltAssertFailed(const char* expression, const char* message, const char* file, JPH::uint line)
{
    TraceLog(LOG_ERROR, "JOLT: assert failed %s:%u: (%s) %s", file, line, expression, message ? message : "");
    return true; // break into the debugger
}
#endif

void PhysicsWorld::InitJolt()
{
    JPH::RegisterDefaultAllocator();
    JPH::Trace = JoltTrace;
    JPH_IF_ENABLE_ASSERTS(JPH::AssertFailed = JoltAssertFailed;)
    JPH::Factory::sInstance = new JPH::Factory();
    JPH::RegisterTypes();
    TraceLog(LOG_INFO, "JOLT: initialized (version %d.%d.%d)", JPH_VERSION_MAJOR, JPH_VERSION_MINOR, JPH_VERSION_PATCH);
}

void PhysicsWorld::ShutdownJolt()
{
    JPH::UnregisterTypes();
    delete JPH::Factory::sInstance;
    JPH::Factory::sInstance = nullptr;
}

void PhysicsWorld::Initialize()
{
    const JPH::uint maxBodies = 16384;
    const JPH::uint maxBodyPairs = 16384;
    const JPH::uint maxContactConstraints = 8192;

    tempAllocator = new JPH::TempAllocatorImpl(16 * 1024 * 1024);

    int workerThreads = (int)std::thread::hardware_concurrency() - 1;
    if (workerThreads < 1)
        workerThreads = 1;
    jobSystem = new JPH::JobSystemThreadPool(JPH::cMaxPhysicsJobs, JPH::cMaxPhysicsBarriers, workerThreads);

    physicsSystem = new JPH::PhysicsSystem();
    physicsSystem->Init(maxBodies, 0, maxBodyPairs, maxContactConstraints,
                        broadPhaseLayers, objectVsBroadPhaseFilter, objectLayerPairFilter);
    physicsSystem->SetGravity(JPH::Vec3(0.0f, -9.81f, 0.0f));
    accumulator = 0.0f;
}

void PhysicsWorld::Shutdown()
{
    delete physicsSystem;
    physicsSystem = nullptr;
    delete jobSystem;
    jobSystem = nullptr;
    delete tempAllocator;
    tempAllocator = nullptr;
}

int PhysicsWorld::Step(float deltaTime)
{
    accumulator += deltaTime;
    int steps = 0;
    while (accumulator >= FIXED_TIMESTEP && steps < MAX_STEPS_PER_FRAME)
    {
        physicsSystem->Update(FIXED_TIMESTEP, 1, tempAllocator, jobSystem);
        accumulator -= FIXED_TIMESTEP;
        steps++;
    }
    // Drop the backlog after a long hitch instead of spiraling.
    if (steps == MAX_STEPS_PER_FRAME)
        accumulator = 0.0f;
    return steps;
}

JPH::BodyID PhysicsWorld::AddBox(const glm::vec3& position, const glm::quat& rotation, const glm::vec3& halfExtents,
                                 bool dynamic, float friction)
{
    JPH::BodyCreationSettings settings(new JPH::BoxShape(ToJolt(halfExtents)), ToJolt(position), ToJolt(rotation),
                                       dynamic ? JPH::EMotionType::Dynamic : JPH::EMotionType::Static,
                                       dynamic ? layers::DYNAMIC : layers::STATIC);
    settings.mFriction = friction;
    return Bodies().CreateAndAddBody(settings, dynamic ? JPH::EActivation::Activate : JPH::EActivation::DontActivate);
}

void PhysicsWorld::RemoveBody(JPH::BodyID id)
{
    if (id.IsInvalid())
        return;
    Bodies().RemoveBody(id);
    Bodies().DestroyBody(id);
}
