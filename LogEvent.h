#pragma once
#include <string>

struct LogEvent {
    std::string timestamp; // Время события (например, "2025-04-07 14:23:01")
    std::string level;     // Уровень: INFO, WARNING, ERROR, ALERT
    std::string source;    // Источник: USER, ORDER, PRICE, WAREHOUSE, ERROR
    std::string message;   // Текст сообщения

    // Конструктор: если время не передали, оно подставится само
    LogEvent(const std::string& level,
             const std::string& source,
             const std::string& message,
             const std::string& timestamp = getCurrentTimestamp());

    // Получить текущее время в виде строки
    static std::string getCurrentTimestamp();
};
