#include "PriceCalculator.h"
#include "ConfigManager.h"

double PriceCalculator::calculateTax(double amount) {
    double rate = ConfigManager::instance().getDouble("tax_rate", 0.20);
    return amount * rate;
}

double PriceCalculator::calculateShipping(const Order& order) {
    double base = ConfigManager::instance().getDouble("shipping_fee", 10.0);
    if (order.isExpressShipping()) {
        base *= 2.5;
    }
    if (order.getTotalAmount() > 500) {
        base *= 0.5;
    }
    return base;
}

double PriceCalculator::calculateTotal(const Order& order) {
    double tax = calculateTax(order.getTotalAmount());
    double shipping = calculateShipping(order);
    return order.getTotalAmount() + tax + shipping;
}