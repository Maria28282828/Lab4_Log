#pragma once
#include <memory>
#include <string>
#include "ILogFormatter.h"
#include "TextFormatter.h"
#include "JsonFormatter.h"
#include "CsvFormatter.h"

class FormatterFactory {
public:
    static std::shared_ptr<ILogFormatter> createFormatter(const std::string& type) {
        if (type == "text") return std::make_shared<TextFormatter>();
        if (type == "json") return std::make_shared<JsonFormatter>();
        if (type == "csv")  return std::make_shared<CsvFormatter>();
        return std::make_shared<TextFormatter>(); 
    }
};