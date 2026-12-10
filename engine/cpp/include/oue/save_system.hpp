#pragma once
#include <filesystem>
#include <string>
#include <unordered_map>
namespace oue {
class SaveSystem {
public:
    explicit SaveSystem(std::filesystem::path filePath);
    bool Load();
    bool Save() const;
    void Set(std::string key, std::string value);
    [[nodiscard]] std::string Get(const std::string& key, std::string fallback = {}) const;
    void SetInt(const std::string& key, int value);
    [[nodiscard]] int GetInt(const std::string& key, int fallback = 0) const;
private:
    std::filesystem::path filePath_;
    std::unordered_map<std::string, std::string> values_;
};
} // namespace oue
