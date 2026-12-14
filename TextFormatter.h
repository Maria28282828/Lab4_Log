#pragma once
#include "ILogFormatter.h"
#include <sstream>

class TextFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) override {
        std::stringstream ss;
        ss << "[" << event.timestamp << "] "
           << "[" << event.level << "] "
           << "[" << event.source << "] "
           << event.message;
        return ss.str();
    }
};