#pragma once
#include "raylib.h"
#include <string>
#include <vector>
namespace oue {
class Renderer {
public:
    Renderer() = default;
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;
    bool Initialize(const char* vertexShaderPath, const char* fragmentShaderPath);
    bool Apply(Model& model);
    void BeginScene(const Camera3D& camera) const;
    void EndScene() const;
    void Shutdown();
    [[nodiscard]] bool IsReady() const noexcept { return ready_; }
private:
    std::string vertexPath_;
    std::string fragmentPath_;
    std::vector<Model*> appliedModels_;
    bool ready_{false};
};
} // namespace oue
