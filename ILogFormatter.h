#pragma once
#include <string>
#include "LogEvent.h"

class ILogFormatter {
public:
    virtual ~ILogFormatter() = default;
    virtual std::string format(const LogEvent& event) = 0;
};