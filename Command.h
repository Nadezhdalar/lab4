#pragma once

#include <string>
#include <vector>
#include <memory>

// Предварительное объявление: команда знает только о существовании ShopFacade
class ShopFacade;

class Command {
protected:
    ShopFacade& facade_; // Ссылка на фасад — единственный адресат команды

public:
    explicit Command(ShopFacade& facade) : facade_(facade) {}

    // Виртуальный деструктор обязателен для базового полиморфного класса
    virtual ~Command() = default;

    // Чисто виртуальный метод выполнения команды
    virtual void execute() = 0;

    // Название команды для истории и логов
    virtual std::string getName() const = 0;
};

class CommandHistory {
private:
    std::vector<std::unique_ptr<Command>> history_;

public:
    CommandHistory() = default;

    // Сохранить выполненную команду в историю
    void push(std::unique_ptr<Command> command);

    // Получить указатель на последнюю выполненную команду (или nullptr, если история пуста)
    const Command* getLastCommand() const;

    // Количество команд в истории и вывод журнала
    size_t size() const;
    void printHistory() const;
};
