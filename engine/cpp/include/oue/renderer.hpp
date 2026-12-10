#pragma once

#include "raylib.h"

namespace oue {

class Renderer {
public:
    Renderer() = default;
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    bool Initialize(const char* vertexShaderPath, const char* fragmentShaderPath);
    void Apply(Model& model) const;
    void BeginScene(const Camera3D& camera) const;
    void EndScene() const;
    void Shutdown();

    [[nodiscard]] bool IsReady() const noexcept { return ready_; }

private:
    Shader lightingShader_{};
    int lightDirectionLocation_{-1};
    int ambientColorLocation_{-1};
    int lightColorLocation_{-1};
    int baseColorLocation_{-1};
    bool ready_{false};
};

} // namespace oue
