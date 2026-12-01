#pragma once

#include "Command.h"
#include "Product.h"
#include <string>
#include <vector>

// ==========================================
// Команды управления товарами (ProductCommands.h)
// ==========================================

// 1. Добавление товара
class AddProductCommand : public Command {
private:
    std::string type_;
    std::string name_;
    double price_;
    int quantity_;
    double weight_;

public:
    AddProductCommand(ShopFacade& facade,
                      const std::string& type,
                      const std::string& name,
                      double price,
                      int quantity,
                      double weight = -1.0);

    void execute() override;
    std::string getName() const override { return "AddProductCommand"; }
};

// 2. Изменение цены товара (использует атрибут Price в рублях из ЛР №1)
class ChangePriceCommand : public Command {
private:
    int productId_;
    Price newPrice_; // Единицы измерения: целые рубли (валидация в классе Price)

public:
    ChangePriceCommand(ShopFacade& facade, int productId, const Price& newPrice);

    void execute() override;
    std::string getName() const override { return "ChangePriceCommand"; }
};

// 3. Изменение остатка товара
class ChangeQuantityCommand : public Command {
private:
    int productId_;
    int delta_;

public:
    ChangeQuantityCommand(ShopFacade& facade, int productId, int delta);

    void execute() override;
    std::string getName() const override { return "ChangeQuantityCommand"; }
};

// 4. Перемещение товара между складами
class MoveProductCommand : public Command {
private:
    int productId_;
    int newWarehouseId_;

public:
    MoveProductCommand(ShopFacade& facade, int productId, int newWarehouseId);

    void execute() override;
    std::string getName() const override { return "MoveProductCommand"; }
};

// 5. Удаление товара
class RemoveProductCommand : public Command {
private:
    int productId_;

public:
    RemoveProductCommand(ShopFacade& facade, int productId);

    void execute() override;
    std::string getName() const override { return "RemoveProductCommand"; }
};

// ==========================================
// Команды управления заказами (OrderCommands.h)
// ==========================================

// 6. Создание заказа
class CreateOrderCommand : public Command {
private:
    std::string customer_;
    std::vector<int> items_;
    std::string deliveryType_;

public:
    CreateOrderCommand(ShopFacade& facade,
                       const std::string& customer,
                       const std::vector<int>& items,
                       const std::string& deliveryType);

    void execute() override;
    std::string getName() const override { return "CreateOrderCommand"; }
};

// 7. Отмена заказа
class CancelOrderCommand : public Command {
private:
    int orderId_;

public:
    CancelOrderCommand(ShopFacade& facade, int orderId);

    void execute() override;
    std::string getName() const override { return "CancelOrderCommand"; }
};

// 8. Подтверждение оплаты заказа
class ConfirmPaymentCommand : public Command {
private:
    int orderId_;

public:
    ConfirmPaymentCommand(ShopFacade& facade, int orderId);

    void execute() override;
    std::string getName() const override { return "ConfirmPaymentCommand"; }
};

// 9. Отправка заказа в доставку
class ShipOrderCommand : public Command {
private:
    int orderId_;

public:
    ShipOrderCommand(ShopFacade& facade, int orderId);

    void execute() override;
    std::string getName() const override { return "ShipOrderCommand"; }
};

// ==========================================
// Команды просмотра (ViewCommands.h)
// ==========================================

// 10. Просмотр статистики магазина
class ShowStatisticsCommand : public Command {
public:
    explicit ShowStatisticsCommand(ShopFacade& facade);

    void execute() override;
    std::string getName() const override { return "ShowStatisticsCommand"; }
};

// 11. Просмотр списка товаров на складе
class ShowProductsCommand : public Command {
public:
    explicit ShowProductsCommand(ShopFacade& facade);

    void execute() override;
    std::string getName() const override { return "ShowProductsCommand"; }
};

// 12. Просмотр списка активных заказов
class ShowOrdersCommand : public Command {
public:
    explicit ShowOrdersCommand(ShopFacade& facade);

    void execute() override;
    std::string getName() const override { return "ShowOrdersCommand"; }
};
