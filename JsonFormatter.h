#pragma once
#include "ILogFormatter.h"
#include <sstream>
#include <string>

class JsonFormatter : public ILogFormatter {
private:
    std::string escape(const std::string& str) {
        std::string result;
        for (char c : str) {
            if (c == '"') result += "\\\"";
            else if (c == '\\') result += "\\\\";
            else if (c == '\n') result += "\\n";
            else result += c;
        }
        return result;
    }

public:
    std::string format(const LogEvent& event) override {
        std::stringstream ss;
        ss << "{\"timestamp\":\"" << escape(event.timestamp) << "\", "
           << "\"level\":\"" << escape(event.level) << "\", "
           << "\"source\":\"" << escape(event.source) << "\", "
           << "\"message\":\"" << escape(event.message) << "\"}";
        return ss.str();
    }
};