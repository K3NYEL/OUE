#pragma once
#include "oue/core/input.hpp"
#include "oue/world/physics.hpp"
#include "raylib.h"
namespace oue {
class PlayerController {
public:
    PlayerController();
    void SetActive(bool active);
    void Update(float deltaTime, const Input& input, const CollisionWorld& world);
    [[nodiscard]] const Camera3D& GetCamera() const noexcept { return camera_; }
    [[nodiscard]] Vector3 Position() const noexcept { return position_; }
    void SetPosition(Vector3 position);
private:
    void RefreshCamera();
    Camera3D camera_{};
    Vector3 position_{0.0f, 0.0f, 0.0f};
    Vector3 velocity_{0.0f, 0.0f, 0.0f};
    float yaw_{-45.0f};
    float pitch_{-12.0f};
    bool grounded_{false};
    bool active_{false};
};
} // namespace oue
