#include "oue/gameplay/player_controller.hpp"
#include "raymath.h"
#include <algorithm>
#include <cmath>
namespace oue {
namespace {
constexpr Vector3 kPlayerHalfExtents{0.32f, 0.90f, 0.32f};
constexpr float kMouseSensitivity = 0.10f;
constexpr float kWalkSpeed = 5.5f;
constexpr float kSprintSpeed = 8.0f;
constexpr float kGravity = 22.0f;
constexpr float kJumpSpeed = 7.0f;
}
PlayerController::PlayerController() {
    camera_.position = {position_.x, position_.y + 1.62f, position_.z};
    camera_.target = {camera_.position.x, camera_.position.y, camera_.position.z + 1.0f};
    camera_.up = {0.0f, 1.0f, 0.0f};
    camera_.fovy = 75.0f;
    camera_.projection = CAMERA_PERSPECTIVE;
    RefreshCamera();
}
void PlayerController::SetActive(bool active) {
    active_ = active;
    if (active_) DisableCursor();
    else EnableCursor();
}
void PlayerController::SetPosition(Vector3 position) {
    position_ = position;
    velocity_ = {0.0f, 0.0f, 0.0f};
    RefreshCamera();
}
void PlayerController::RefreshCamera() {
    const float yaw = DEG2RAD * yaw_;
    const float pitch = DEG2RAD * pitch_;
    const Vector3 forward{
        std::cos(pitch) * std::sin(yaw),
        std::sin(pitch),
        std::cos(pitch) * std::cos(yaw)
    };
    camera_.position = {position_.x, position_.y + 1.62f, position_.z};
    camera_.target = Vector3Add(camera_.position, forward);
}
void PlayerController::Update(float deltaTime, const Input& input, const CollisionWorld& world) {
    if (!active_) return;
    const float dt = std::clamp(deltaTime, 0.0f, 0.05f);

    const Vector2 mouse = input.MouseDelta();
    yaw_ += mouse.x * kMouseSensitivity;
    pitch_ = std::clamp(pitch_ - mouse.y * kMouseSensitivity, -85.0f, 85.0f);

    const float yaw = DEG2RAD * yaw_;
    const Vector3 forward{std::sin(yaw), 0.0f, std::cos(yaw)};
    const Vector3 right{std::cos(yaw), 0.0f, -std::sin(yaw)};
    Vector3 wish{0.0f, 0.0f, 0.0f};
    if (input.Down(KEY_W)) wish = Vector3Add(wish, forward);
    if (input.Down(KEY_S)) wish = Vector3Subtract(wish, forward);
    if (input.Down(KEY_D)) wish = Vector3Add(wish, right);
    if (input.Down(KEY_A)) wish = Vector3Subtract(wish, right);
    if (Vector3LengthSqr(wish) > 0.0f) wish = Vector3Normalize(wish);

    const float speed = input.Down(KEY_LEFT_SHIFT) ? kSprintSpeed : kWalkSpeed;
    velocity_.x = wish.x * speed;
    velocity_.z = wish.z * speed;

    if (grounded_ && input.Pressed(KEY_SPACE)) {
        velocity_.y = kJumpSpeed;
        grounded_ = false;
    }
    velocity_.y -= kGravity * dt;

    world.MoveAabb(position_, kPlayerHalfExtents,
                   {velocity_.x * dt, velocity_.y * dt, velocity_.z * dt}, grounded_);
    if (grounded_ && velocity_.y < 0.0f) velocity_.y = 0.0f;
    RefreshCamera();
}
} // namespace oue
