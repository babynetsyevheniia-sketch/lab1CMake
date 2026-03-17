#include "Order.h"
#include "Logger.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <algorithm>

std::string Order::currentTime() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);

    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

Order::Order(int id, const std::string& name, double amount,
    const std::vector<std::string>& orderItems,
    const std::string& payment, bool express)
    : id(id), customerName(name), totalAmount(amount),
    status("new"), items(orderItems), paymentMethod(payment),
    expressShipping(express) {
    createdAt = currentTime();
    updatedAt = createdAt;

    Logger::instance().debug("Order created: ID=" + std::to_string(id) +
        ", Customer=" + name + ", Amount=" + std::to_string(amount));
}

int Order::getId() const { return id; }
std::string Order::getCustomerName() const { return customerName; }
double Order::getTotalAmount() const { return totalAmount; }
std::string Order::getStatus() const { return status; }
std::vector<std::string> Order::getItems() const { return items; }
std::string Order::getPaymentMethod() const { return paymentMethod; }
bool Order::isExpressShipping() const { return expressShipping; }
std::string Order::getCreatedAt() const { return createdAt; }

bool Order::setStatus(const std::string& newStatus) {
    static const std::vector<std::string> validStatuses =
    { "new", "processing", "shipped", "delivered" };

    if (std::find(validStatuses.begin(), validStatuses.end(), newStatus) != validStatuses.end()) {
        std::string oldStatus = status;
        status = newStatus;
        updatedAt = currentTime();

        Logger::instance().debug("Order " + std::to_string(id) +
            " status changed: " + oldStatus + " -> " + newStatus);
        return true;
    }

    Logger::instance().warning("Invalid status transition for order " +
        std::to_string(id) + ": " + newStatus);
    return false;
}

void Order::updateTimestamp() {
    updatedAt = currentTime();
}