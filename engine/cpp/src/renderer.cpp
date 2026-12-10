#include "oue/renderer.hpp"

namespace oue {

Renderer::~Renderer() {
    Shutdown();
}

bool Renderer::Initialize(const char* vertexShaderPath, const char* fragmentShaderPath) {
    lightingShader_ = LoadShader(vertexShaderPath, fragmentShaderPath);
    if (lightingShader_.id == 0) {
        TraceLog(LOG_ERROR, "OUE: failed to load global lighting shaders");
        return false;
    }

    lightDirectionLocation_ = GetShaderLocation(lightingShader_, "lightDirection");
    ambientColorLocation_ = GetShaderLocation(lightingShader_, "ambientColor");
    lightColorLocation_ = GetShaderLocation(lightingShader_, "lightColor");
    baseColorLocation_ = GetShaderLocation(lightingShader_, "baseColor");

    const Vector3 lightDirection = Vector3Normalize({-0.45f, -1.0f, -0.35f});
    const Vector4 ambient = {0.31f, 0.31f, 0.31f, 1.0f};
    const Vector4 direct = {0.92f, 0.92f, 0.92f, 1.0f};
    const Vector4 base = {1.0f, 1.0f, 1.0f, 1.0f};

    SetShaderValue(lightingShader_, lightDirectionLocation_, &lightDirection, SHADER_UNIFORM_VEC3);
    SetShaderValue(lightingShader_, ambientColorLocation_, &ambient, SHADER_UNIFORM_VEC4);
    SetShaderValue(lightingShader_, lightColorLocation_, &direct, SHADER_UNIFORM_VEC4);
    SetShaderValue(lightingShader_, baseColorLocation_, &base, SHADER_UNIFORM_VEC4);

    ready_ = true;
    return true;
}

void Renderer::Apply(Model& model) const {
    if (!ready_ || model.materialCount <= 0) return;

    for (int index = 0; index < model.materialCount; ++index) {
        model.materials[index].shader = lightingShader_;
    }
}

void Renderer::BeginScene(const Camera3D& camera) const {
    BeginMode3D(camera);
}

void Renderer::EndScene() const {
    EndMode3D();
}

void Renderer::Shutdown() {
    if (lightingShader_.id != 0) {
        UnloadShader(lightingShader_);
        lightingShader_ = {};
    }
    ready_ = false;
}

} // namespace oue
