#ifndef PROP_OBJECT_H
#define PROP_OBJECT_H

#include "../GameObject.h"

#include <Jolt/Physics/Body/BodyID.h>

// Scenery object. Until models arrive through the Asset Cooker it is drawn as a colored box.
// A prop with collision gets a Jolt box body (static or dynamic); decorative props skip physics.
class PropObject : public GameObject
{
public:
    void Initialize(Scene& scene) override;
    void Update(Scene& scene, float deltaTime) override;
    void Draw(Scene& scene) override;
    void Shutdown(Scene& scene) override;

    glm::vec3 size = glm::vec3(1.0f);
    Color color = { 140, 98, 57, 255 };
    bool hasCollision = true;
    bool dynamic = false;

    JPH::BodyID bodyId;
};

#endif
