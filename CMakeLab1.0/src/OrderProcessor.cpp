#include "OrderProcessor.h"
#include "Logger.h"
#include "EventDispatcher.h"

OrderProcessor::OrderProcessor() : totalProcessed(0), totalRevenue(0.0) {}

bool OrderProcessor::processOrder(Order& order) {
    Logger::instance().info("Processing order " + std::to_string(order.getId()));
    Logger::instance().audit("PROCESS_START", "order_id=" + std::to_string(order.getId()));

    if (!validator.validate(order)) {
        Logger::instance().error("Order validation failed: " + std::to_string(order.getId()));
        return false;
    }

    if (!order.setStatus("processing")) {
        Logger::instance().error("Cannot set processing status for order " +
            std::to_string(order.getId()));
        return false;
    }

    double total = calculator.calculateTotal(order);
    Logger::instance().info("Order " + std::to_string(order.getId()) +
        " total: $" + std::to_string(total));

    totalProcessed++;
    totalRevenue += total;

    Logger::instance().stats("orders_processed", totalProcessed);
    Logger::instance().stats("total_revenue", totalRevenue);

    Logger::instance().audit("PROCESS_END", "order_id=" + std::to_string(order.getId()) +
        ", status=success");

    EventDispatcher::instance().dispatch("order_processed",
        "Order " + std::to_string(order.getId()) + " processed");

    return true;
}

bool OrderProcessor::shipOrder(Order& order) {
    if (order.getStatus() != "processing") {
        Logger::instance().error("Cannot ship order " + std::to_string(order.getId()) +
            " — status: " + order.getStatus());
        Logger::instance().audit("SHIP_FAILED", "invalid_status=" + order.getStatus());
        return false;
    }

    order.setStatus("shipped");

    Logger::instance().info("Shipped order " + std::to_string(order.getId()) +
        " to " + order.getCustomerName());

    double shippingCost = calculator.calculateShipping(order);
    Logger::instance().stats("shipping_cost", shippingCost);
    Logger::instance().audit("SHIP_SUCCESS", "order_id=" + std::to_string(order.getId()));

    EventDispatcher::instance().dispatch("order_shipped",
        "Order " + std::to_string(order.getId()) + " shipped");

    return true;
}

bool OrderProcessor::deliverOrder(Order& order) {
    if (order.getStatus() != "shipped") {
        Logger::instance().error("Cannot deliver order " + std::to_string(order.getId()) +
            " — status: " + order.getStatus());
        return false;
    }

    order.setStatus("delivered");

    Logger::instance().info("Delivered order " + std::to_string(order.getId()) +
        " to " + order.getCustomerName());
    Logger::instance().audit("DELIVERY_SUCCESS", "customer=" + order.getCustomerName());

    EventDispatcher::instance().dispatch("order_delivered",
        "Order " + std::to_string(order.getId()) + " delivered");

    return true;
}

int OrderProcessor::getTotalProcessed() const {
    return totalProcessed;
}

double OrderProcessor::getTotalRevenue() const {
    return totalRevenue;
}