#pragma once
#include "ILogFormatter.h"
#include <sstream>
#include <string>

class CsvFormatter : public ILogFormatter {
private:
    std::string sanitize(const std::string& str) {
        std::string result;
        for (char c : str) {
            if (c == ';' || c == '\n') result += ' ';
            else result += c;
        }
        return result;
    }

public:
    std::string format(const LogEvent& event) override {
        std::stringstream ss;
        ss << sanitize(event.timestamp) << ";"
           << sanitize(event.level) << ";"
           << sanitize(event.source) << ";"
           << sanitize(event.message);
        return ss.str();
    }
};