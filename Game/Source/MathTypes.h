#ifndef MATH_TYPES_H
#define MATH_TYPES_H

// Gameplay math uses GLM. These helpers convert to the raylib (rendering)
// and Jolt (physics) types at the system boundaries.

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <raylib.h>
#include <Jolt/Jolt.h>

inline Vector3 ToRaylib(const glm::vec3& v) { return { v.x, v.y, v.z }; }
inline glm::vec3 ToGlm(const Vector3& v) { return { v.x, v.y, v.z }; }

inline JPH::Vec3 ToJolt(const glm::vec3& v) { return JPH::Vec3(v.x, v.y, v.z); }
inline JPH::Quat ToJolt(const glm::quat& q) { return JPH::Quat(q.x, q.y, q.z, q.w); }
inline glm::vec3 ToGlm(JPH::Vec3Arg v) { return { v.GetX(), v.GetY(), v.GetZ() }; }
inline glm::quat ToGlm(JPH::QuatArg q) { return glm::quat(q.GetW(), q.GetX(), q.GetY(), q.GetZ()); }

#endif
