#include "oue/world/scene.hpp"
#include <algorithm>
#include <utility>
namespace oue {
SceneObject& Scene::Add(SceneObject object) {
    objects_.push_back(std::move(object));
    return objects_.back();
}
bool Scene::Remove(const std::string& name) {
    const auto oldSize = objects_.size();
    std::erase_if(objects_, [&name](const SceneObject& object) { return object.name == name; });
    return objects_.size() != oldSize;
}
void Scene::Clear() { objects_.clear(); }
void Scene::Draw() const {
    for (const SceneObject& object : objects_) {
        if (!object.visible || object.model == nullptr) continue;
        DrawModelEx(*object.model, object.position, object.rotationAxis,
                    object.rotationDegrees, object.scale, object.tint);
    }
}
} // namespace oue
