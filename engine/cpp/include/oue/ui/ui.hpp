#pragma once
#include "raylib.h"
#include <string>
namespace oue {
struct UiTheme {
    Color background{7, 10, 15, 255};
    Color panel{16, 23, 32, 255};
    Color accent{220, 43, 61, 255};
    Color text{235, 240, 246, 255};
    Color muted{145, 158, 176, 255};
};
class Ui {
public:
    explicit Ui(UiTheme theme = {}) : theme_(theme) {}
    void DrawMainMenu(const std::string& title, const std::string& subtitle) const;
    void DrawPause() const;
    void DrawHud(int wave, int score, int health) const;
private:
    UiTheme theme_;
};
} // namespace oue
