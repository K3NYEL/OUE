#include "raylib.h"
#include "raymath.h"
#include "oue/renderer.hpp"

#include <array>

namespace {

constexpr int kWindowWidth = 1440;
constexpr int kWindowHeight = 900;

struct RenderObject {
    Model model{};
    Vector3 position{};
    Vector3 scale{1.0f, 1.0f, 1.0f};
    Color tint{WHITE};
};

void DrawObject(const RenderObject& object, const oue::Renderer& renderer) {
    DrawModelEx(
        object.model,
        object.position,
        {0.0f, 1.0f, 0.0f},
        0.0f,
        object.scale,
        object.tint
    );
    (void)renderer;
}

} // namespace

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(kWindowWidth, kWindowHeight, "OUE Engine | C++");
    SetTargetFPS(144);

    oue::Renderer renderer;
    if (!renderer.Initialize("shaders/global_lighting.vs", "shaders/global_lighting.fs")) {
        CloseWindow();
        return 1;
    }

    Camera3D camera{};
    camera.position = {12.0f, 10.0f, 12.0f};
    camera.target = {0.0f, 1.0f, 0.0f};
    camera.up = {0.0f, 1.0f, 0.0f};
    camera.fovy = 55.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    RenderObject ground{
        LoadModelFromMesh(GenMeshPlane(60.0f, 60.0f, 1, 1)),
        {0.0f, 0.0f, 0.0f},
        {1.0f, 1.0f, 1.0f},
        Color{175, 178, 181, 255}
    };
    RenderObject block{
        LoadModelFromMesh(GenMeshCube(2.0f, 3.0f, 2.0f)),
        {0.0f, 1.5f, 0.0f},
        {1.0f, 1.0f, 1.0f},
        Color{105, 110, 116, 255}
    };
    RenderObject lowPoly{
        LoadModelFromMesh(GenMeshSphere(1.15f, 8, 6)),
        {-3.0f, 1.15f, 0.0f},
        {1.0f, 1.0f, 1.0f},
        Color{145, 148, 151, 255}
    };

    renderer.Apply(ground.model);
    renderer.Apply(block.model);
    renderer.Apply(lowPoly.model);

    while (!WindowShouldClose()) {
        UpdateCamera(&camera, CAMERA_ORBITAL);

        BeginDrawing();
        ClearBackground(Color{55, 57, 60, 255});

        renderer.BeginScene(camera);
        DrawObject(ground, renderer);
        DrawObject(block, renderer);
        DrawObject(lowPoly, renderer);
        DrawGrid(30, 1.0f);
        renderer.EndScene();

        DrawRectangle(16, 16, 310, 68, Fade(BLACK, 0.55f));
        DrawText("OUE ENGINE // C++ RENDERER", 28, 27, 18, RAYWHITE);
        DrawText("Global matte directional lighting", 28, 52, 14, LIGHTGRAY);
        DrawFPS(GetScreenWidth() - 90, 18);

        EndDrawing();
    }

    UnloadModel(ground.model);
    UnloadModel(block.model);
    UnloadModel(lowPoly.model);
    renderer.Shutdown();
    CloseWindow();
    return 0;
}
