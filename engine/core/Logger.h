#pragma once
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>

namespace uts::core {
enum class LogLevel { Info, Warning, Error };
class Logger {
public:
    static Logger& instance();
    bool open(const std::filesystem::path& file);
    void write(LogLevel level, const std::string& message);
private:
    Logger() = default;
    std::mutex mutex_;
    std::ofstream file_;
};
}
