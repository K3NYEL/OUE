#include "oue/resources/assets.hpp"
namespace oue {
AssetManager::~AssetManager() { UnloadAll(); }
Model* AssetManager::LoadModelAsset(const std::string& id, const std::string& path) {
    if (auto it = models_.find(id); it != models_.end()) return &it->second;
    if (!FileExists(path.c_str())) {
        TraceLog(LOG_WARNING, "OUE: model asset missing: %s", path.c_str());
        return nullptr;
    }
    Model model = LoadModel(path.c_str());
    if (model.meshCount <= 0 || model.materialCount <= 0) {
        TraceLog(LOG_WARNING, "OUE: model asset could not be loaded: %s", path.c_str());
        if (model.meshCount > 0 || model.materialCount > 0) UnloadModel(model);
        return nullptr;
    }
    auto [it, inserted] = models_.emplace(id, model);
    return inserted ? &it->second : nullptr;
}
Sound* AssetManager::LoadSoundAsset(const std::string& id, const std::string& path) {
    if (auto it = sounds_.find(id); it != sounds_.end()) return &it->second;
    if (!FileExists(path.c_str())) {
        TraceLog(LOG_WARNING, "OUE: audio asset missing: %s", path.c_str());
        return nullptr;
    }
    if (!audioInitialized_) {
        InitAudioDevice();
        audioInitialized_ = IsAudioDeviceReady();
        if (!audioInitialized_) return nullptr;
    }
    Sound sound = LoadSound(path.c_str());
    if (sound.frameCount == 0) return nullptr;
    auto [it, inserted] = sounds_.emplace(id, sound);
    return inserted ? &it->second : nullptr;
}
Model* AssetManager::FindModel(const std::string& id) {
    auto it = models_.find(id);
    return it == models_.end() ? nullptr : &it->second;
}
Sound* AssetManager::FindSound(const std::string& id) {
    auto it = sounds_.find(id);
    return it == sounds_.end() ? nullptr : &it->second;
}
void AssetManager::UnloadAll() {
    for (auto& [id, sound] : sounds_) { (void)id; UnloadSound(sound); }
    sounds_.clear();
    for (auto& [id, model] : models_) { (void)id; UnloadModel(model); }
    models_.clear();
    if (audioInitialized_) { CloseAudioDevice(); audioInitialized_ = false; }
}
} // namespace oue
