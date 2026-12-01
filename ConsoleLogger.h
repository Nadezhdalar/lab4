#pragma once
#include "ILogger.h"
#include "ILogFormatter.h"
#include <memory>

class ConsoleLogger : public ILogger {
private:
    std::unique_ptr<ILogFormatter> formatter_;

public:
    // В конструктор можно сразу передать нужный форматтер (по умолчанию будет TextFormatter)
    explicit ConsoleLogger(std::unique_ptr<ILogFormatter> formatter = nullptr);
    ~ConsoleLogger() override = default;

    void log(const LogEvent& event) override;
    void setFormatter(std::unique_ptr<ILogFormatter> formatter) override;
};
