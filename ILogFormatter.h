#pragma once
#include <string>

// Предварительное объявление структуры события
struct LogEvent;

class ILogFormatter {
public:
    // Виртуальный деструктор для безопасного полиморфного удаления
    virtual ~ILogFormatter() = default;

    // Преобразовать событие в строку нужного формата (Text, JSON или CSV)
    virtual std::string format(const LogEvent& event) const = 0;
};
