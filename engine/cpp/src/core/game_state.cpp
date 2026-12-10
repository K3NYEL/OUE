#include "oue/core/game_state.hpp"
#include <algorithm>
namespace oue {
bool GameStateController::Transition(GameState next) noexcept {
    const bool allowed =
        (state_ == GameState::MainMenu && next == GameState::Playing) ||
        (state_ == GameState::Playing && (next == GameState::Paused || next == GameState::Intermission || next == GameState::Results)) ||
        (state_ == GameState::Paused && (next == GameState::Playing || next == GameState::MainMenu)) ||
        (state_ == GameState::Intermission && (next == GameState::Playing || next == GameState::Results)) ||
        (state_ == GameState::Results && next == GameState::MainMenu);
    if (allowed) state_ = next;
    return allowed;
}
WaveDirector::WaveDirector(float intermissionSeconds)
    : intermissionDuration_(std::max(0.0f, intermissionSeconds)) {}
void WaveDirector::Start() {
    wave_ = 1;
    intermission_ = false;
    remaining_ = 0.0f;
}
void WaveDirector::Update(float deltaTime) {
    if (!intermission_) return;
    remaining_ = std::max(0.0f, remaining_ - std::max(0.0f, deltaTime));
    if (remaining_ <= 0.0f) { intermission_ = false; ++wave_; }
}
void WaveDirector::NotifyObjectiveCompleted() {
    if (wave_ <= 0 || intermission_) return;
    intermission_ = true;
    remaining_ = intermissionDuration_;
}
} // namespace oue
