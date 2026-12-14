#pragma once
#include <string>
#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>

struct LogEvent {
    std::string timestamp;
    std::string level;   
    std::string source; 
    std::string message;

    LogEvent(const std::string& lvl, const std::string& src, const std::string& msg)
        : level(lvl), source(src), message(msg) {
        auto now = std::chrono::system_clock::now();
        auto in_time_t = std::chrono::system_clock::to_time_t(now);
        std::stringstream ss;
        ss << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %H:%M:%S");
        timestamp = ss.str();
    }
};