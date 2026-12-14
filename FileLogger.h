#pragma once
#include "ILogger.h"
#include <fstream>
#include <iostream>

class FileLogger : public ILogger {
private:
    std::ofstream file_;
    std::shared_ptr<ILogFormatter> formatter_;

public:
    FileLogger(const std::string& filename, std::shared_ptr<ILogFormatter> formatter)
        : formatter_(formatter) {
        file_.open(filename, std::ios::app);
        if (!file_.is_open()) {
            throw std::runtime_error("Не удалось открыть файл: " + filename);
        }
    }

    ~FileLogger() {
        if (file_.is_open()) {
            file_.close();
        }
    }

    void log(const LogEvent& event) override {
        if (file_.is_open()) {
            file_ << formatter_->format(event) << std::endl;
        }
    }

    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override {
        formatter_ = formatter;
    }
};