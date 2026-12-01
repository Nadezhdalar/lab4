#pragma once
#include <vector>
#include <string>
#include <memory>
#include <map>
#include "Observers.h"
#include "Order.h"
#include "Product.h"
#include "ILogger.h"

class PaymentSystem {
private:
    double shopBalance_ = 0.0;
    std::map<int, double> paidOrders_; // orderId -> оплаченная сумма

public:
    PaymentSystem() = default;

    // Проведение оплаты заказа
    bool processPayment(int orderId, double amount);

    // Возврат средств при отмене заказа
    bool refund(int orderId);

    // Просмотр текущего баланса магазина
    double checkBalance() const;
};

class OrderManager : public IObserver {
private:
    std::vector<std::shared_ptr<Order>> orders_;
    std::vector<std::string> customers_;
    double turnover_;
    int maxActiveOrders_;
    int activeOrdersCount_;
    int paidOrdersCount_;
    int nextOrderId_;
    std::shared_ptr<ILogger> logger_;

public:
    OrderManager(int maxActiveOrders = 100, std::shared_ptr<ILogger> logger = nullptr);

    void setLogger(std::shared_ptr<ILogger> logger) { logger_ = std::move(logger); }

    std::shared_ptr<Order> createOrder(const std::string& customer,
                                       const std::vector<std::shared_ptr<Product>>& items,
                                       const std::string& deliveryType = "pickup");

    // Новые методы по ТЗ ЛР №3
    bool confirmPayment(int orderId);
    bool shipOrder(int orderId);
    bool cancelOrder(int orderId);

    std::shared_ptr<Order> findOrderById(int orderId) const;
    bool hasActiveOrderWithProduct(int productId) const;

    void printAllOrders() const;
    void getStatistics(int warehouseLoad) const;

    void onOrderEvent(const OrderEvent& event) override;
    void updateStatus(std::shared_ptr<Order> order, OrderStatus newStatus);

    double getTurnover() const;
    int getCustomerCount() const;
    int getActiveOrdersCount() const;
    int getMaxActiveOrders() const { return maxActiveOrders_; }
};
