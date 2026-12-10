#include "oue/core/game_state.hpp"
#include "oue/resources/save_system.hpp"
#include "oue/world/physics.hpp"
#include <cassert>
#include <filesystem>
int main() {
    oue::GameStateController state;
    assert(state.Current() == oue::GameState::MainMenu);
    assert(state.Transition(oue::GameState::Playing));
    assert(!state.Transition(oue::GameState::MainMenu));
    assert(state.Transition(oue::GameState::Paused));
    assert(state.Transition(oue::GameState::Playing));

    oue::WaveDirector waves(2.0f);
    waves.Start();
    assert(waves.CurrentWave() == 1);
    waves.NotifyObjectiveCompleted();
    assert(waves.IsIntermission());
    waves.Update(1.0f);
    assert(waves.IsIntermission());
    waves.Update(1.1f);
    assert(!waves.IsIntermission());
    assert(waves.CurrentWave() == 2);

    oue::CollisionWorld world;
    world.AddStaticBox({0.0f, 1.0f, 0.0f}, {1.0f, 1.0f, 1.0f});
    Vector3 feet{0.0f, 0.0f, 3.0f};
    bool grounded = false;
    world.MoveAabb(feet, {0.3f, 0.9f, 0.3f}, {0.0f, -0.2f, -3.0f}, grounded);
    assert(feet.z > 1.2f);
    assert(grounded);

    const auto path = std::filesystem::temp_directory_path() / "oue_core_test_profile.oue";
    std::error_code error;
    std::filesystem::remove(path, error);
    oue::SaveSystem save(path);
    assert(save.Load());
    save.SetInt("record", 12345);
    save.Set("profile", "test");
    assert(save.Save());
    oue::SaveSystem loaded(path);
    assert(loaded.Load());
    assert(loaded.GetInt("record", -1) == 12345);
    assert(loaded.Get("profile") == "test");
    assert(loaded.GetInt("missing", 77) == 77);
    std::filesystem::remove(path, error);
    return 0;
}
