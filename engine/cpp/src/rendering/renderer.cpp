#include "oue/rendering/renderer.hpp"
#include <algorithm>
namespace oue {
namespace {
constexpr Vector3 kLightDirection{-0.45f, -1.0f, -0.35f};
constexpr Vector4 kAmbient{0.31f, 0.31f, 0.31f, 1.0f};
constexpr Vector4 kDirect{0.92f, 0.92f, 0.92f, 1.0f};
constexpr Vector4 kBase{1.0f, 1.0f, 1.0f, 1.0f};
}
bool Renderer::Initialize(const char* vertexShaderPath, const char* fragmentShaderPath) {
    if (ready_) return true;
    if (!FileExists(vertexShaderPath) || !FileExists(fragmentShaderPath)) {
        TraceLog(LOG_ERROR, "OUE: lighting shader files were not found");
        return false;
    }
    Shader probe = LoadShader(vertexShaderPath, fragmentShaderPath);
    if (probe.id == 0) {
        TraceLog(LOG_ERROR, "OUE: lighting shader compilation failed");
        return false;
    }
    UnloadShader(probe);
    vertexPath_ = vertexShaderPath;
    fragmentPath_ = fragmentShaderPath;
    ready_ = true;
    return true;
}
bool Renderer::Apply(Model& model) {
    if (!ready_ || model.materialCount <= 0) return false;
    if (std::find(appliedModels_.begin(), appliedModels_.end(), &model) != appliedModels_.end()) return true;
    for (int index = 0; index < model.materialCount; ++index) {
        Shader shader = LoadShader(vertexPath_.c_str(), fragmentPath_.c_str());
        if (shader.id == 0) {
            TraceLog(LOG_ERROR, "OUE: could not create material lighting shader");
            return false;
        }
        const int lightDirection = GetShaderLocation(shader, "lightDirection");
        const int ambientColor = GetShaderLocation(shader, "ambientColor");
        const int lightColor = GetShaderLocation(shader, "lightColor");
        const int baseColor = GetShaderLocation(shader, "baseColor");
        SetShaderValue(shader, lightDirection, &kLightDirection, SHADER_UNIFORM_VEC3);
        SetShaderValue(shader, ambientColor, &kAmbient, SHADER_UNIFORM_VEC4);
        SetShaderValue(shader, lightColor, &kDirect, SHADER_UNIFORM_VEC4);
        SetShaderValue(shader, baseColor, &kBase, SHADER_UNIFORM_VEC4);
        // Each material owns its shader; UnloadModel() releases it exactly once.
        model.materials[index].shader = shader;
    }
    appliedModels_.push_back(&model);
    return true;
}
void Renderer::BeginScene(const Camera3D& camera) const { BeginMode3D(camera); }
void Renderer::EndScene() const { EndMode3D(); }
void Renderer::Shutdown() {
    // Shader handles are owned by Model materials and released by UnloadModel().
    appliedModels_.clear();
    vertexPath_.clear();
    fragmentPath_.clear();
    ready_ = false;
}
} // namespace oue
