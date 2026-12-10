#pragma once
#include "raylib.h"
#include <vector>
namespace oue {
struct Aabb {
    Vector3 minimum{};
    Vector3 maximum{};
};
class CollisionWorld {
public:
    void AddStaticBox(Vector3 center, Vector3 halfExtents);
    void Clear();
    void MoveAabb(Vector3& feetPosition, Vector3 halfExtents, Vector3 displacement, bool& grounded) const;
    [[nodiscard]] bool Overlaps(Vector3 center, Vector3 halfExtents) const;
    [[nodiscard]] const std::vector<Aabb>& StaticBoxes() const noexcept { return boxes_; }
private:
    std::vector<Aabb> boxes_;
};
} // namespace oue
