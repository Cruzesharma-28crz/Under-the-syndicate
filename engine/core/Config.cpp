#include "core/Config.h"
#include <algorithm>
#include <cctype>
#include <fstream>

namespace uts::core {
namespace {
std::string trim(std::string value) {
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    const auto last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}
}
void Config::setDefaults() {
    values_ = {{"window.width","960"},{"window.height","540"},
               {"window.fullscreen","false"},{"window.vsync","true"},
               {"performance.target_fps","30"},{"graphics.quality","low"}};
}
bool Config::load(const std::filesystem::path& path) {
    std::ifstream input(path);
    if (!input) return false;
    std::string line;
    while (std::getline(input, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#' || line[0] == ';') continue;
        const auto split = line.find('=');
        if (split == std::string::npos) continue;
        const auto key = trim(line.substr(0, split));
        const auto value = trim(line.substr(split + 1));
        if (!key.empty()) values_[key] = value;
    }
    return true;
}
bool Config::save(const std::filesystem::path& path) const {
    std::ofstream output(path, std::ios::trunc);
    if (!output) return false;
    for (const auto& item : values_) output << item.first << '=' << item.second << '\n';
    return output.good();
}
int Config::getInt(const std::string& key, int fallback) const {
    const auto it = values_.find(key);
    if (it == values_.end()) return fallback;
    try { std::size_t used=0; const int value=std::stoi(it->second,&used); return used==it->second.size()?value:fallback; }
    catch (...) { return fallback; }
}
bool Config::getBool(const std::string& key, bool fallback) const {
    const auto it = values_.find(key);
    if (it == values_.end()) return fallback;
    std::string value=it->second;
    std::transform(value.begin(),value.end(),value.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});
    if (value=="true" || value=="1" || value=="yes" || value=="on") return true;
    if (value=="false" || value=="0" || value=="no" || value=="off") return false;
    return fallback;
}
std::string Config::getString(const std::string& key, const std::string& fallback) const {
    const auto it=values_.find(key); return it==values_.end()?fallback:it->second;
}
void Config::set(const std::string& key,const std::string& value) { values_[key]=value; }
}
