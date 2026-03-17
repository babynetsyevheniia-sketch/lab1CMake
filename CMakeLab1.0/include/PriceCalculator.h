#ifndef PRICE_CALCULATOR_H
#define PRICE_CALCULATOR_H

#include "Order.h"

class PriceCalculator {
public:
    double calculateTax(double amount);
    double calculateShipping(const Order& order);
    double calculateTotal(const Order& order);
};

#endif // PRICE_CALCULATOR_H