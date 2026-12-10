#pragma once
#include "raylib.h"
#include <string>
#include <vector>
namespace oue {
struct SceneObject {
    std::string name;
    Model* model{nullptr};
    Vector3 position{0.0f, 0.0f, 0.0f};
    Vector3 rotationAxis{0.0f, 1.0f, 0.0f};
    float rotationDegrees{0.0f};
    Vector3 scale{1.0f, 1.0f, 1.0f};
    Color tint{WHITE};
    bool visible{true};
};
class Scene {
public:
    SceneObject& Add(SceneObject object);
    bool Remove(const std::string& name);
    void Clear();
    void Draw() const;
    [[nodiscard]] const std::vector<SceneObject>& Objects() const noexcept { return objects_; }
private:
    std::vector<SceneObject> objects_;
};
} // namespace oue
