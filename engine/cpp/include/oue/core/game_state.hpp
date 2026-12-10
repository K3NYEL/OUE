#pragma once
namespace oue {
enum class GameState { MainMenu, Playing, Paused, Intermission, Results };
class GameStateController {
public:
    [[nodiscard]] GameState Current() const noexcept { return state_; }
    bool Transition(GameState next) noexcept;
private:
    GameState state_{GameState::MainMenu};
};
class WaveDirector {
public:
    explicit WaveDirector(float intermissionSeconds = 20.0f);
    void Start();
    void Update(float deltaTime);
    void NotifyObjectiveCompleted();
    [[nodiscard]] int CurrentWave() const noexcept { return wave_; }
    [[nodiscard]] float IntermissionRemaining() const noexcept { return remaining_; }
    [[nodiscard]] bool IsIntermission() const noexcept { return intermission_; }
private:
    int wave_{0};
    float intermissionDuration_;
    float remaining_{0.0f};
    bool intermission_{false};
};
} // namespace oue
