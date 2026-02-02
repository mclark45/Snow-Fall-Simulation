#include "Logger.hpp"
#include <iostream>
#include <chrono>
#include <ctime>

std::vector<LogEntry> Logger::messages_;
std::ofstream Logger::file_;

std::string Logger::current_time_string() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);

    std::tm timeInfo;
    localtime_s(&timeInfo, &t);

    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%H:%M:%S", &timeInfo);
    return std::string(buffer);
}

void Logger::Init(const std::string& filename) {
    file_.open(filename, std::ios::out | std::ios::trunc);
    if (!file_) {
        std::cerr << "[LOGGER ERROR] Failed to open log file: " << filename << "\n";
    }
}

void Logger::Shutdown() {
    if (file_.is_open()) {
        file_.close();
    }
}

void Logger::Log(const std::string& message) {
    std::string formatted = "[" + current_time_string() + "] " + message;

    messages_.push_back({ LogType::Info, formatted });

    if (file_.is_open()) {
        file_ << "[INFO] " << formatted << "\n";
        file_.flush();
    }
}

void Logger::Warn(const std::string& message) {
    std::string formatted = "[" + current_time_string() + "] " + message;

    messages_.push_back({ LogType::Warning, formatted });

    if (file_.is_open()) {
        file_ << "[WARN] " << formatted << "\n";
        file_.flush();
    }
}

void Logger::Err(const std::string& message) {
    std::string formatted = "[" + current_time_string() + "] " + message;

    messages_.push_back({ LogType::Error, formatted });

    if (file_.is_open()) {
        file_ << "[ERROR] " << formatted << "\n";
        file_.flush();
    }
}