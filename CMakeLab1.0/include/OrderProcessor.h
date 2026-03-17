#ifndef ORDER_PROCESSOR_H
#define ORDER_PROCESSOR_H

#include "Order.h"
#include "OrderValidator.h"
#include "PriceCalculator.h"

class OrderProcessor {
private:
    OrderValidator validator;
    PriceCalculator calculator;

    int totalProcessed;
    double totalRevenue;

public:
    OrderProcessor();

    bool processOrder(Order& order);
    bool shipOrder(Order& order);
    bool deliverOrder(Order& order);

    int getTotalProcessed() const;
    double getTotalRevenue() const;
};

#endif // ORDER_PROCESSOR_H