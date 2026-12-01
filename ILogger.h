#pragma once
#include <memory>

// Предварительное объявление (forward declaration), 
// чтобы компилятор знал о существовании этих типов до того, как мы их напишем
struct LogEvent;
class ILogFormatter;

class ILogger {
public:
    // Виртуальный деструктор обязателен для интерфейсов (требование C++17)
    virtual ~ILogger() = default;

    // Записать событие в лог
    virtual void log(const LogEvent& event) = 0;

    // Установить форматтер (передаем владение через unique_ptr)
    virtual void setFormatter(std::unique_ptr<ILogFormatter> formatter) = 0;
};
