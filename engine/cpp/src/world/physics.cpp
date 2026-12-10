#include "oue/world/physics.hpp"
#include <algorithm>
namespace oue {
void CollisionWorld::AddStaticBox(Vector3 center, Vector3 halfExtents) {
    boxes_.push_back({
        {center.x - halfExtents.x, center.y - halfExtents.y, center.z - halfExtents.z},
        {center.x + halfExtents.x, center.y + halfExtents.y, center.z + halfExtents.z}
    });
}
void CollisionWorld::Clear() { boxes_.clear(); }
bool CollisionWorld::Overlaps(Vector3 center, Vector3 half) const {
    const Vector3 min{center.x-half.x, center.y-half.y, center.z-half.z};
    const Vector3 max{center.x+half.x, center.y+half.y, center.z+half.z};
    for (const Aabb& box : boxes_) {
        if (max.x > box.minimum.x && min.x < box.maximum.x &&
            max.y > box.minimum.y && min.y < box.maximum.y &&
            max.z > box.minimum.z && min.z < box.maximum.z) return true;
    }
    return false;
}
void CollisionWorld::MoveAabb(Vector3& feet, Vector3 half, Vector3 delta, bool& grounded) const {
    grounded = false;
    Vector3 center{feet.x, feet.y + half.y, feet.z};
    center.x += delta.x;
    if (Overlaps(center, half)) center.x -= delta.x;
    center.z += delta.z;
    if (Overlaps(center, half)) center.z -= delta.z;
    center.y += delta.y;
    if (center.y - half.y < 0.0f) {
        center.y = half.y;
        grounded = true;
    }
    if (Overlaps(center, half)) {
        center.y -= delta.y;
        if (delta.y < 0.0f) grounded = true;
    }
    feet = {center.x, center.y - half.y, center.z};
}
} // namespace oue
