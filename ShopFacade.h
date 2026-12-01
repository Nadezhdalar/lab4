#pragma once

#include "ILogger.h"
#include "LoggingProxy.h"
#include <string>
#include <vector>
#include <memory>

class Warehouse;
class ShopMediator;
class Command;
class CommandHistory;
class Handler;

class ShopFacade {
private:
    Warehouse& warehouse_;
    ShopMediator& mediator_;
    std::shared_ptr<ILogger> logger_;
    std::unique_ptr<CommandHistory> history_;
    std::unique_ptr<Handler> chainHead_;

public:
    // Передаем logger со значением по умолчанию nullptr, чтобы старый код создания ShopFacade работал без изменений
    ShopFacade(Warehouse& warehouse, ShopMediator& mediator, std::shared_ptr<ILogger> logger = nullptr);
    ~ShopFacade();

    ShopFacade(const ShopFacade&) = delete;
    ShopFacade& operator=(const ShopFacade&) = delete;

    // --- Управление логированием ---
    std::shared_ptr<ILogger> getLogger() const { return logger_; }
    void setLoggerMode(const std::string& type, const std::string& filename = "shop.log");
    void setLogFormat(const std::string& format);

    // --- Управление товарами ---
    void addProduct(const std::string& type, const std::string& name, double price, int quantity, double weight = -1.0);
    void changePrice(int productId, double newPrice);
    void changePrice(const std::string& productName, double newPrice);
    void changeQuantity(int productId, int delta);
    void moveProduct(int productId, int newWarehouseId);
    void removeProduct(int productId);
    void listProducts() const;

    // --- Управление заказами ---
    void createOrder(const std::string& customer, const std::vector<int>& productIds, const std::string& deliveryType);
    void cancelOrder(int orderId);
    void confirmPayment(int orderId);
    void shipOrder(int orderId);
    void listOrders() const;
    void getStatistics() const;

    // --- Работа с командами и пользовательским вводом ---
    void executeCommand(std::unique_ptr<Command> cmd);
    void processInput(const std::string& input);
};
