#pragma once
#include "raylib.h"
namespace oue {
class Input {
public:
    [[nodiscard]] bool Pressed(int key) const { return IsKeyPressed(key); }
    [[nodiscard]] bool Down(int key) const { return IsKeyDown(key); }
    [[nodiscard]] bool Released(int key) const { return IsKeyReleased(key); }
    [[nodiscard]] bool MousePressed(int button) const { return IsMouseButtonPressed(button); }
    [[nodiscard]] Vector2 MousePosition() const { return GetMousePosition(); }
    [[nodiscard]] Vector2 MouseDelta() const { return GetMouseDelta(); }
    [[nodiscard]] float MouseWheel() const { return GetMouseWheelMove(); }
};
} // namespace oue
