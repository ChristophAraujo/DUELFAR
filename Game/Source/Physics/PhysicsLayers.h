#ifndef PHYSICS_LAYERS_H
#define PHYSICS_LAYERS_H

#include <Jolt/Jolt.h>
#include <Jolt/Physics/Collision/ObjectLayer.h>
#include <Jolt/Physics/Collision/BroadPhase/BroadPhaseLayer.h>

// Jolt collision layers.
// Object layers decide which bodies can collide; broad phase layers group them for the broad phase tree.
namespace layers
{
    static constexpr JPH::ObjectLayer STATIC = 0;      // terrain, buildings, large props
    static constexpr JPH::ObjectLayer DYNAMIC = 1;     // movable props, items
    static constexpr JPH::ObjectLayer CHARACTER = 2;   // player, NPCs, enemies, horses
    static constexpr JPH::ObjectLayer TRIGGER = 3;     // sensors (pickups, quest areas)
    static constexpr JPH::ObjectLayer COUNT = 4;
}

namespace bplayers
{
    static constexpr JPH::BroadPhaseLayer STATIC(0);
    static constexpr JPH::BroadPhaseLayer MOVING(1);
    static constexpr JPH::uint COUNT = 2;
}

class BroadPhaseLayerMapping final : public JPH::BroadPhaseLayerInterface
{
public:
    BroadPhaseLayerMapping();

    JPH::uint GetNumBroadPhaseLayers() const override { return bplayers::COUNT; }
    JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer layer) const override;

#if defined(JPH_EXTERNAL_PROFILE) || defined(JPH_PROFILE_ENABLED)
    const char* GetBroadPhaseLayerName(JPH::BroadPhaseLayer layer) const override;
#endif

private:
    JPH::BroadPhaseLayer objectToBroadPhase[layers::COUNT];
};

class ObjectVsBroadPhaseFilter final : public JPH::ObjectVsBroadPhaseLayerFilter
{
public:
    bool ShouldCollide(JPH::ObjectLayer layer, JPH::BroadPhaseLayer bpLayer) const override;
};

class ObjectLayerPairFilter final : public JPH::ObjectLayerPairFilter
{
public:
    bool ShouldCollide(JPH::ObjectLayer a, JPH::ObjectLayer b) const override;
};

#endif
