#pragma once
#include "raylib.h"
#include <string>
#include <unordered_map>
namespace oue {
class AssetManager {
public:
    AssetManager() = default;
    ~AssetManager();
    AssetManager(const AssetManager&) = delete;
    AssetManager& operator=(const AssetManager&) = delete;
    Model* LoadModelAsset(const std::string& id, const std::string& path);
    Sound* LoadSoundAsset(const std::string& id, const std::string& path);
    [[nodiscard]] Model* FindModel(const std::string& id);
    [[nodiscard]] Sound* FindSound(const std::string& id);
    void UnloadAll();
private:
    std::unordered_map<std::string, Model> models_;
    std::unordered_map<std::string, Sound> sounds_;
    bool audioInitialized_{false};
};
} // namespace oue
