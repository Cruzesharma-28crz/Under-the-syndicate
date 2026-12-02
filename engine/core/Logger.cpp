#include "core/Logger.h"
#include <iostream>

namespace uts::core {
Logger& Logger::instance() {
    static Logger logger;
    return logger;
}
bool Logger::open(const std::filesystem::path& file) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::error_code ec;
    if (!file.parent_path().empty()) std::filesystem::create_directories(file.parent_path(), ec);
    file_.open(file, std::ios::out | std::ios::app);
    return file_.good();
}
void Logger::write(LogLevel level, const std::string& message) {
    const char* label = level == LogLevel::Info ? "INFO" :
                        level == LogLevel::Warning ? "WARN" : "ERROR";
    std::lock_guard<std::mutex> lock(mutex_);
    const std::string line = std::string("[") + label + "] " + message;
    std::cout << line << '\n';
    if (file_) file_ << line << '\n';
}
}
