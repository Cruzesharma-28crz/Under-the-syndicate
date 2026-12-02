#pragma once
#include <filesystem>
#include <string>
#include <unordered_map>

namespace uts::core {
class Config {
public:
    void setDefaults();
    bool load(const std::filesystem::path& path);
    bool save(const std::filesystem::path& path) const;
    int getInt(const std::string& key, int fallback) const;
    bool getBool(const std::string& key, bool fallback) const;
    std::string getString(const std::string& key, const std::string& fallback) const;
    void set(const std::string& key, const std::string& value);
private:
    std::unordered_map<std::string, std::string> values_;
};
}
