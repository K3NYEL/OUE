#include "raylib.h"
#include "oue/game_state.hpp"
#include "oue/input.hpp"
#include "oue/physics.hpp"
#include "oue/player_controller.hpp"
#include "oue/renderer.hpp"
#include "oue/save_system.hpp"
#include "oue/scene.hpp"
#include "oue/ui.hpp"

#include <filesystem>

namespace {
constexpr int kWindowWidth = 1440;
constexpr int kWindowHeight = 900;
}

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(kWindowWidth, kWindowHeight, "OUE | Native C++ Engine");
    if (!IsWindowReady()) return 1;
    SetTargetFPS(144);

    oue::Renderer renderer;
    if (!renderer.Initialize("shaders/global_lighting.vs", "shaders/global_lighting.fs")) {
        CloseWindow();
        return 1;
    }

    oue::Ui ui;
    oue::Input input;
    oue::GameStateController state;
    oue::WaveDirector waves(20.0f);
    oue::PlayerController player;
    oue::CollisionWorld collision;
    oue::SaveSystem save(std::filesystem::path("user_data") / "profile.oue");
    if (!save.Load()) TraceLog(LOG_WARNING, "OUE: save file could not be read");
    const int score = save.GetInt("record", 0);
    constexpr int health = 100;

    player.SetPosition({0.0f, 0.0f, 7.0f});
    collision.AddStaticBox({0.0f, 1.5f, 0.0f}, {1.0f, 1.5f, 1.0f});

    Camera3D setupCamera{};
    setupCamera.position = {12.0f, 10.0f, 12.0f};
    setupCamera.target = {0.0f, 1.0f, 0.0f};
    setupCamera.up = {0.0f, 1.0f, 0.0f};
    setupCamera.fovy = 55.0f;
    setupCamera.projection = CAMERA_PERSPECTIVE;

    Model ground = LoadModelFromMesh(GenMeshPlane(60.0f, 60.0f, 1, 1));
    Model block = LoadModelFromMesh(GenMeshCube(2.0f, 3.0f, 2.0f));
    Model lowPoly = LoadModelFromMesh(GenMeshSphere(1.15f, 8, 6));

    if (ground.meshCount == 0 || block.meshCount == 0 || lowPoly.meshCount == 0) {
        TraceLog(LOG_ERROR, "OUE: failed to create renderer validation geometry");
        UnloadModel(ground);
        UnloadModel(block);
        UnloadModel(lowPoly);
        renderer.Shutdown();
        CloseWindow();
        return 1;
    }

    const bool shadersReady =
        renderer.Apply(ground) && renderer.Apply(block) && renderer.Apply(lowPoly);
    if (!shadersReady) {
        UnloadModel(ground);
        UnloadModel(block);
        UnloadModel(lowPoly);
        renderer.Shutdown();
        CloseWindow();
        return 1;
    }

    oue::Scene scene;
    scene.Add({"Ground", &ground, {0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f},
               0.0f, {1.0f, 1.0f, 1.0f}, Color{175, 178, 181, 255}, true});
    scene.Add({"Blockout", &block, {0.0f, 1.5f, 0.0f}, {0.0f, 1.0f, 0.0f},
               0.0f, {1.0f, 1.0f, 1.0f}, Color{105, 110, 116, 255}, true});
    scene.Add({"LowPolySample", &lowPoly, {-3.0f, 1.15f, 0.0f}, {0.0f, 1.0f, 0.0f},
               0.0f, {1.0f, 1.0f, 1.0f}, Color{145, 148, 151, 255}, true});

    while (!WindowShouldClose()) {
        const float deltaTime = GetFrameTime();

        if (state.Current() == oue::GameState::MainMenu && input.Pressed(KEY_ENTER)) {
            waves.Start();
            player.SetActive(true);
            state.Transition(oue::GameState::Playing);
        } else if (state.Current() == oue::GameState::Playing && input.Pressed(KEY_ESCAPE)) {
            player.SetActive(false);
            state.Transition(oue::GameState::Paused);
        } else if (state.Current() == oue::GameState::Paused && input.Pressed(KEY_ESCAPE)) {
            player.SetActive(true);
            state.Transition(oue::GameState::Playing);
        } else if (state.Current() == oue::GameState::Paused && input.Pressed(KEY_Q)) {
            player.SetActive(false);
            state.Transition(oue::GameState::MainMenu);
        }

        if (state.Current() == oue::GameState::Playing) {
            player.Update(deltaTime, input, collision);
            waves.Update(deltaTime);
        }

        BeginDrawing();
        ClearBackground(Color{55, 57, 60, 255});

        if (state.Current() == oue::GameState::MainMenu) {
            ui.DrawMainMenu("CAZADOR DE OLEADAS", "Flat-face directional lighting / Raylib renderer");
        } else {
            renderer.BeginScene(player.GetCamera());
            scene.Draw();
            DrawGrid(30, 1.0f);
            renderer.EndScene();

            if (state.Current() == oue::GameState::Paused) ui.DrawPause();
            else ui.DrawHud(waves.CurrentWave(), score, health);
        }

        DrawFPS(GetScreenWidth() - 90, 18);
        EndDrawing();
    }

    save.SetInt("record", score);
    if (!save.Save()) TraceLog(LOG_WARNING, "OUE: save file could not be written");

    player.SetActive(false);
    scene.Clear();
    UnloadModel(ground);
    UnloadModel(block);
    UnloadModel(lowPoly);
    renderer.Shutdown();
    CloseWindow();
    return 0;
}
