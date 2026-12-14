#pragma once
#include "ILogger.h"
#include <iostream>

class ConsoleLogger : public ILogger {
private:
    std::shared_ptr<ILogFormatter> formatter_;

public:
    ConsoleLogger(std::shared_ptr<ILogFormatter> formatter) : formatter_(formatter) {}

    void log(const LogEvent& event) override {
        std::cout << formatter_->format(event) << std::endl;
    }

    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override {
        formatter_ = formatter;
    }
};