#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include "MathTypes.h"

#include <string>

class Scene;

// Base class for everything that lives in the 3D world.
class GameObject
{
public:
    virtual ~GameObject() = default;

    virtual void Initialize(Scene&) {}
    virtual void Update(Scene&, float) {}
    virtual void Draw(Scene&) {}
    virtual void Shutdown(Scene&) {}

    // World-space AABB, used for culling and spatial queries.
    virtual BoundingBox GetWorldBounds() const;

    glm::mat4 GetTransform() const;

    std::string name;
    glm::vec3 position = glm::vec3(0.0f);
    glm::quat rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
    glm::vec3 scale = glm::vec3(1.0f);
    glm::vec3 localBoundsMin = glm::vec3(-0.5f);
    glm::vec3 localBoundsMax = glm::vec3(0.5f);
    bool active = true;
};

#endif
