#pragma once
#include "ILogger.h"
#include "ILogFormatter.h"

class NullLogger : public ILogger {
public:
    NullLogger() = default;
    ~NullLogger() override = default;

    // Ничего не делаем
    void log(const LogEvent& event) override;
    void setFormatter(std::unique_ptr<ILogFormatter> formatter) override;
};
