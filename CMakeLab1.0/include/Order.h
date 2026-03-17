#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <vector>

// ============================================================
// ВИПРАВЛЕНО: Інкапсуляція даних
// ПРОБЛЕМА: struct Order з публічними полями
// РІШЕННЯ: Клас з приватними полями та геттерами
// ============================================================
class Order {
private:
    int id;
    std::string customerName;
    double totalAmount;
    std::string status;
    std::vector<std::string> items;
    std::string createdAt;
    std::string updatedAt;
    std::string paymentMethod;
    bool expressShipping;

    std::string currentTime();

public:
    Order(int id, const std::string& name, double amount,
        const std::vector<std::string>& orderItems,
        const std::string& payment, bool express = false);

    int getId() const;
    std::string getCustomerName() const;
    double getTotalAmount() const;
    std::string getStatus() const;
    std::vector<std::string> getItems() const;
    std::string getPaymentMethod() const;
    bool isExpressShipping() const;
    std::string getCreatedAt() const;

    bool setStatus(const std::string& newStatus);
    void updateTimestamp();
};

#endif // ORDER_H