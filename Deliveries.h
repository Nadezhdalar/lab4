#pragma once
#include <string>
#include <memory>
#include <vector>

class Order;

// Абстрактный класс для всех способов доставки (из Delivery.h)
class Delivery {
public:
    virtual ~Delivery() = default;

    virtual double getCost(const Order& order) const = 0;
    virtual std::string getEstimatedTime() const = 0;
    virtual bool isAvailable(const Order& order) const = 0;
};

// Курьерская доставка (из CourierDelivery.h)
class CourierDelivery : public Delivery {
private:
    double baseCost_;
    double freeThreshold_;

public:
    CourierDelivery(double baseCost = 500.0, double freeThreshold = 5000.0);

    double getCost(const Order& order) const override;
    std::string getEstimatedTime() const override;
    bool isAvailable(const Order& order) const override;
};

// Самовывоз (из PickupDelivery.h)
class PickupDelivery : public Delivery {
private:
    std::string pickupPoint_;

public:
    PickupDelivery(const std::string& pickupPoint = "Главный офис (ул. Ленина, 1)");

    double getCost(const Order& order) const override;
    std::string getEstimatedTime() const override;
    bool isAvailable(const Order& order) const override;
};

// Почтовая доставка (из PostDelivery.h)
class PostDelivery : public Delivery {
private:
    double costPerKg_;

public:
    PostDelivery(double costPerKg = 150.0);

    double getCost(const Order& order) const override;
    std::string getEstimatedTime() const override;
    bool isAvailable(const Order& order) const override;
};

// Заместитель доставки с проверками и кешированием (из DeliveryProxy.h)
class DeliveryProxy : public Delivery {
private:
    std::shared_ptr<Delivery> realDelivery_;

    mutable double cachedCost_;
    mutable bool hasCache_;
    mutable int cachedOrderId_;
    mutable double cachedWeight_;
    mutable double cachedTotalPrice_;
    mutable size_t cachedItemsCount_;

public:
    DeliveryProxy(std::shared_ptr<Delivery> realDelivery);

    double getCost(const Order& order) const override;
    std::string getEstimatedTime() const override;
    bool isAvailable(const Order& order) const override;
    void invalidateCache() const;

    friend DeliveryProxy& operator<<(DeliveryProxy& proxy, Order& order);
};

// Координатор доставки (из DeliveryService.h)
class DeliveryService {
public:
    DeliveryService() = default;
    ~DeliveryService() = default;

    std::shared_ptr<Delivery> createDelivery(const std::string& type) const;
    bool scheduleDelivery(Order& order);
    std::vector<std::string> getAvailableMethods() const;
};
