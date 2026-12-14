#pragma once
#include "ILogger.h"

class LoggingProxy : public ILogger {
private:
    std::shared_ptr<ILogger> currentLogger_;
    std::shared_ptr<ILogFormatter> formatter_;

public:
    LoggingProxy(std::shared_ptr<ILogger> logger, std::shared_ptr<ILogFormatter> formatter)
        : currentLogger_(logger), formatter_(formatter) {
        currentLogger_->setFormatter(formatter_);
    }

    void log(const LogEvent& event) override {
        currentLogger_->log(event);
    }

    void setLogger(std::shared_ptr<ILogger> logger) {
        currentLogger_ = logger;
        currentLogger_->setFormatter(formatter_);
    }

    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override {
        formatter_ = formatter;
        currentLogger_->setFormatter(formatter_);
    }
};