#include "oue/ui/ui.hpp"
namespace oue {
void Ui::DrawMainMenu(const std::string& title, const std::string& subtitle) const {
    const int width = GetScreenWidth(), height = GetScreenHeight();
    DrawRectangle(0, 0, width, height, theme_.background);
    DrawRectangle(0, 0, width / 3, height, Color{11, 16, 23, 255});
    DrawRectangle(width / 3, 0, 3, height, theme_.accent);
    DrawText("O U E  /  UNDER OUR EYES", 42, 38, 18, theme_.muted);
    DrawText(title.c_str(), 42, height / 2 - 44, 42, theme_.text);
    DrawText(subtitle.c_str(), 44, height / 2 + 12, 18, theme_.muted);
    DrawRectangle(42, height - 100, 260, 48, theme_.accent);
    DrawText("ENTER  /  START", 62, height - 86, 20, theme_.text);
    DrawText("C++ ENGINE", width - 150, height - 36, 14, theme_.muted);
}
void Ui::DrawPause() const {
    const int width = GetScreenWidth(), height = GetScreenHeight();
    DrawRectangle(0, 0, width, height, Fade(BLACK, 0.72f));
    DrawRectangle(width / 2 - 190, height / 2 - 75, 380, 150, theme_.panel);
    DrawRectangle(width / 2 - 190, height / 2 - 75, 4, 150, theme_.accent);
    DrawText("PAUSED", width / 2 - 72, height / 2 - 30, 32, theme_.text);
    DrawText("ESC  /  RESUME", width / 2 - 78, height / 2 + 20, 16, theme_.muted);
}
void Ui::DrawHud(int wave, int score, int health) const {
    DrawRectangle(18, 18, 270, 92, Fade(BLACK, 0.62f));
    DrawRectangle(18, 18, 4, 92, theme_.accent);
    DrawText(TextFormat("WAVE  %02i", wave), 34, 30, 20, theme_.text);
    DrawText(TextFormat("SCORE  %08i", score), 34, 58, 16, theme_.muted);
    DrawText(TextFormat("STATUS  %i", health), 34, 82, 14, theme_.muted);
}
} // namespace oue
