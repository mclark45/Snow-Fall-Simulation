#pragma once

#include <string>
#include <vector>
#include <fstream>

enum class LogType {
    Info,
    Warning,
    Error
};

struct LogEntry {
    LogType type;
    std::string message;
};

class Logger {
public:
    static void Log(const std::string& message);
    static void Warn(const std::string& message);
    static void Err(const std::string& message);

    static void Init(const std::string& filename);
    static void Shutdown();

private:
    static std::vector<LogEntry> messages_;
    static std::ofstream file_;

    static std::string current_time_string();
};


