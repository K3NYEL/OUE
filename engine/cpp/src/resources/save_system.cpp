#include "oue/resources/save_system.hpp"
#include <charconv>
#include <fstream>
#include <system_error>
#include <utility>
namespace oue {
SaveSystem::SaveSystem(std::filesystem::path filePath) : filePath_(std::move(filePath)) {}
bool SaveSystem::Load() {
    values_.clear();
    std::ifstream input(filePath_);
    if (!input) return !std::filesystem::exists(filePath_);
    std::string line;
    while (std::getline(input, line)) {
        const auto split = line.find('=');
        if (split == std::string::npos || split == 0) continue;
        values_[line.substr(0, split)] = line.substr(split + 1);
    }
    return input.eof();
}
bool SaveSystem::Save() const {
    std::error_code error;
    if (!filePath_.parent_path().empty()) {
        std::filesystem::create_directories(filePath_.parent_path(), error);
        if (error) return false;
    }
    auto temporary = filePath_;
    temporary += ".tmp";
    {
        std::ofstream output(temporary, std::ios::trunc);
        if (!output) return false;
        for (const auto& [key, value] : values_) {
            if (key.find_first_of("\r\n=") != std::string::npos ||
                value.find_first_of("\r\n") != std::string::npos) continue;
            output << key << '=' << value << '\n';
        }
        output.flush();
        if (!output) return false;
    }
    std::filesystem::rename(temporary, filePath_, error);
    if (error) {
        std::filesystem::remove(filePath_, error);
        error.clear();
        std::filesystem::rename(temporary, filePath_, error);
    }
    return !error;
}
void SaveSystem::Set(std::string key, std::string value) {
    if (key.empty() || key.find_first_of("\r\n=") != std::string::npos ||
        value.find_first_of("\r\n") != std::string::npos) return;
    values_[std::move(key)] = std::move(value);
}
std::string SaveSystem::Get(const std::string& key, std::string fallback) const {
    const auto it = values_.find(key);
    return it == values_.end() ? std::move(fallback) : it->second;
}
void SaveSystem::SetInt(const std::string& key, int value) { Set(key, std::to_string(value)); }
int SaveSystem::GetInt(const std::string& key, int fallback) const {
    const std::string value = Get(key);
    int parsed{};
    const auto result = std::from_chars(value.data(), value.data() + value.size(), parsed);
    return result.ec == std::errc{} && result.ptr == value.data() + value.size() ? parsed : fallback;
}
} // namespace oue
