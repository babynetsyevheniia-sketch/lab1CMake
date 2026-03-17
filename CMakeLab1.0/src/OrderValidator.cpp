#include "OrderValidator.h"
#include "Logger.h"
#include <algorithm>
#include <vector>
#include <string>

bool OrderValidator::validate(const Order& order) {
    if (order.getId() <= 0) {
        Logger::instance().debug("Invalid order ID: " + std::to_string(order.getId()));
        return false;
    }
    if (order.getCustomerName().empty()) {
        Logger::instance().debug("Order has no customer name");
        return false;
    }
    if (order.getTotalAmount() <= 0) {
        Logger::instance().debug("Order has invalid amount: " + std::to_string(order.getTotalAmount()));
        return false;
    }
    if (order.getItems().empty()) {
        Logger::instance().debug("Order has no items");
        return false;
    }

    std::vector<std::string> validPayments = { "credit_card", "bank_transfer", "cash" };
    if (std::find(validPayments.begin(), validPayments.end(), order.getPaymentMethod()) == validPayments.end()) {
        Logger::instance().debug("Invalid payment method: " + order.getPaymentMethod());
        return false;
    }

    Logger::instance().debug("Order " + std::to_string(order.getId()) + " validated successfully");
    return true;
}