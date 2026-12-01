#include "Warehouse.h"
#include "OrderManager.h"
#include "Deliveries.h"
#include "ShopMediator.h"
#include "ShopFacade.h"
#include "LoggingProxy.h"
#include "ConsoleLogger.h"
#include "LogFormatters.h"
#include <iostream>
#include <memory>
#include <string>
#include <limits>

void runScenario1(ShopFacade& shop) {
    shop.processInput("set_logger console");
    shop.processInput("set_format text");
    shop.processInput("add product Smartphone 100 2");
    shop.processInput("create order 1");
}

void runScenario2(ShopFacade& shop) {
    shop.processInput("add product Laptop 1000 3");
    shop.processInput("set_logger file logs.json");
    shop.processInput("set_format json");
    shop.processInput("change price Laptop 850");
    shop.processInput("set_logger console");
    shop.processInput("set_format text");
}

void runScenario3(ShopFacade& shop) {
    shop.processInput("ship order 101");
    shop.processInput("set_logger null");
    shop.processInput("cancel order 101");
    shop.processInput("set_logger console");
    shop.processInput("status");
}

void runScenario4(ShopFacade& shop) {
    shop.processInput("set_format csv");
    shop.processInput("show warehouse");
    shop.processInput("set_format text");
    shop.processInput("show warehouse");
}

void runInteractiveMode(ShopFacade& shop) {
    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line) || line == "exit") {
            break;
        }
        if (!line.empty()) {
            shop.processInput(line);
        }
    }
}

int main() {

    std::setlocale(LC_ALL, ".UTF8");
    auto logger = std::make_shared<LoggingProxy>(
        std::make_unique<ConsoleLogger>(std::make_unique<TextFormatter>()),
        std::make_unique<TextFormatter>()
    );

    Warehouse warehouse(logger);
    OrderManager orderManager(100, logger);
    PaymentSystem paymentSystem;
    DeliveryService deliveryService;
    ShopMediator mediator(warehouse, orderManager, paymentSystem, deliveryService);
    ShopFacade shop(warehouse, mediator, logger);

    int choice = -1;
    while (true) {
        std::cout << "\n1. Сценарий 1\n"
                  << "2. Сценарий 2\n"
                  << "3. Сценарий 3\n"
                  << "4. Сценарий 4\n"
                  << "5. Все сценарии\n"
                  << "6. Ввод команд\n"
                  << "0. Выход\n"
                  << "> ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 0) {
            break;
        }

        switch (choice) {
            case 1:
                runScenario1(shop);
                break;
            case 2:
                runScenario2(shop);
                break;
            case 3:
                runScenario3(shop);
                break;
            case 4:
                runScenario4(shop);
                break;
            case 5:
                runScenario1(shop);
                runScenario2(shop);
                runScenario3(shop);
                runScenario4(shop);
                break;
            case 6:
                runInteractiveMode(shop);
                break;
            default:
                break;
        }
    }

    return 0;
}
