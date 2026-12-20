#include "GameObject.h"

#include <cfloat>

glm::mat4 GameObject::GetTransform() const
{
    glm::mat4 transform = glm::translate(glm::mat4(1.0f), position);
    transform *= glm::mat4_cast(rotation);
    return glm::scale(transform, scale);
}

BoundingBox GameObject::GetWorldBounds() const
{
    // Transform the 8 local corners and take the enclosing box.
    glm::mat4 transform = GetTransform();
    glm::vec3 worldMin(FLT_MAX);
    glm::vec3 worldMax(-FLT_MAX);
    for (int i = 0; i < 8; i++)
    {
        glm::vec3 corner((i & 1) ? localBoundsMax.x : localBoundsMin.x,
                         (i & 2) ? localBoundsMax.y : localBoundsMin.y,
                         (i & 4) ? localBoundsMax.z : localBoundsMin.z);
        glm::vec3 world = glm::vec3(transform * glm::vec4(corner, 1.0f));
        worldMin = glm::min(worldMin, world);
        worldMax = glm::max(worldMax, world);
    }
    return { ToRaylib(worldMin), ToRaylib(worldMax) };
}
