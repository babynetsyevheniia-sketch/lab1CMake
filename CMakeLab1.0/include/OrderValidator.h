#ifndef ORDER_VALIDATOR_H
#define ORDER_VALIDATOR_H

#include "Order.h"

class OrderValidator {
public:
    bool validate(const Order& order);
};

#endif // ORDER_VALIDATOR_H