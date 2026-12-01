#include "NullLogger.h"
#include "LogEvent.h"

void NullLogger::log(const LogEvent& /*event*/) {
    // Ничего не делаем (отключение логирования)
}

void NullLogger::setFormatter(std::unique_ptr<ILogFormatter> /*formatter*/) {
    // Форматтер не используется, так как вывод отключен
}
