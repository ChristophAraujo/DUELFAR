#include "PhysicsLayers.h"

BroadPhaseLayerMapping::BroadPhaseLayerMapping()
{
    objectToBroadPhase[layers::STATIC] = bplayers::STATIC;
    objectToBroadPhase[layers::DYNAMIC] = bplayers::MOVING;
    objectToBroadPhase[layers::CHARACTER] = bplayers::MOVING;
    objectToBroadPhase[layers::TRIGGER] = bplayers::STATIC;
}

JPH::BroadPhaseLayer BroadPhaseLayerMapping::GetBroadPhaseLayer(JPH::ObjectLayer layer) const
{
    JPH_ASSERT(layer < layers::COUNT);
    return objectToBroadPhase[layer];
}

#if defined(JPH_EXTERNAL_PROFILE) || defined(JPH_PROFILE_ENABLED)
const char* BroadPhaseLayerMapping::GetBroadPhaseLayerName(JPH::BroadPhaseLayer layer) const
{
    switch ((JPH::BroadPhaseLayer::Type)layer)
    {
    case (JPH::BroadPhaseLayer::Type)bplayers::STATIC: return "STATIC";
    case (JPH::BroadPhaseLayer::Type)bplayers::MOVING: return "MOVING";
    default: return "INVALID";
    }
}
#endif

bool ObjectVsBroadPhaseFilter::ShouldCollide(JPH::ObjectLayer layer, JPH::BroadPhaseLayer bpLayer) const
{
    switch (layer)
    {
    case layers::STATIC:
        return bpLayer == bplayers::MOVING;
    case layers::DYNAMIC:
    case layers::CHARACTER:
        return true;
    case layers::TRIGGER:
        return bpLayer == bplayers::MOVING;
    default:
        return false;
    }
}

bool ObjectLayerPairFilter::ShouldCollide(JPH::ObjectLayer a, JPH::ObjectLayer b) const
{
    switch (a)
    {
    case layers::STATIC:
        return b == layers::DYNAMIC || b == layers::CHARACTER;
    case layers::DYNAMIC:
        return b != layers::TRIGGER;
    case layers::CHARACTER:
        return true;
    case layers::TRIGGER:
        return b == layers::CHARACTER;
    default:
        return false;
    }
}
