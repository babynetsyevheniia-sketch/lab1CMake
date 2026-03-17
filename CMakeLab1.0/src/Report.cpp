#include "Report.h"
#include "Logger.h"
#include <map>
#include <iomanip>
#include <sstream>

// ============================================================
// SummaryReport
// ============================================================
std::string SummaryReport::name() const { return "Summary"; }

std::string SummaryReport::generate(const std::vector<Order>& orders) {
    Logger::instance().debug("Generating Summary Report");

    std::ostringstream oss;
    oss << "\n=== SUMMARY REPORT ===\n";
    oss << "Total orders: " << orders.size() << "\n";

    double total = 0;
    int processedCount = 0;

    for (const auto& o : orders) {
        total += o.getTotalAmount();
        std::string status = o.getStatus();
        if (status == "processing" || status == "shipped" || status == "delivered") {
            processedCount++;
        }
    }

    oss << "Total revenue: $" << std::fixed << std::setprecision(2) << total << "\n";
    oss << "Processed orders: " << processedCount << "\n";
    return oss.str();
}

// ============================================================
// DetailedReport
// ============================================================
std::string DetailedReport::name() const { return "Detailed"; }

std::string DetailedReport::generate(const std::vector<Order>& orders) {
    Logger::instance().debug("Generating Detailed Report");

    std::ostringstream oss;
    oss << "\n=== DETAILED REPORT ===\n";

    for (const auto& o : orders) {
        oss << "Order #" << o.getId() << " | " << o.getCustomerName()
            << " | $" << std::fixed << std::setprecision(2) << o.getTotalAmount()
            << " | " << o.getStatus() << " | " << o.getPaymentMethod() << "\n";

        for (const auto& item : o.getItems()) {
            oss << "  - " << item << "\n";
        }

        oss << "  Created: " << o.getCreatedAt() << "\n";
    }

    return oss.str();
}

// ============================================================
// CustomerReport
// ============================================================
std::string CustomerReport::name() const { return "Customer"; }

std::string CustomerReport::generate(const std::vector<Order>& orders) {
    Logger::instance().debug("Generating Customer Report");

    std::ostringstream oss;
    oss << "\n=== CUSTOMER REPORT ===\n";

    std::map<std::string, double> customerTotals;
    std::map<std::string, int> customerOrderCount;

    for (const auto& o : orders) {
        customerTotals[o.getCustomerName()] += o.getTotalAmount();
        customerOrderCount[o.getCustomerName()]++;
    }

    for (const auto& [name, total] : customerTotals) {
        oss << name << ": $" << std::fixed << std::setprecision(2) << total
            << " (" << customerOrderCount[name] << " orders)\n";
    }

    return oss.str();
}

// ============================================================
// PaymentMethodReport
// ============================================================
std::string PaymentMethodReport::name() const { return "PaymentMethod"; }

std::string PaymentMethodReport::generate(const std::vector<Order>& orders) {
    Logger::instance().debug("Generating Payment Method Report");

    std::ostringstream oss;
    oss << "\n=== PAYMENT METHOD REPORT ===\n";

    std::map<std::string, double> methodTotals;
    std::map<std::string, int> methodCounts;

    for (const auto& o : orders) {
        methodTotals[o.getPaymentMethod()] += o.getTotalAmount();
        methodCounts[o.getPaymentMethod()]++;
    }

    for (const auto& [method, total] : methodTotals) {
        oss << method << ": $" << std::fixed << std::setprecision(2) << total
            << " (" << methodCounts[method] << " orders)\n";
    }

    return oss.str();
}

// ============================================================
// StatusReport
// ============================================================
std::string StatusReport::name() const { return "Status"; }

std::string StatusReport::generate(const std::vector<Order>& orders) {
    Logger::instance().debug("Generating Status Report");

    std::ostringstream oss;
    oss << "\n=== STATUS REPORT ===\n";

    std::map<std::string, int> statusCounts;
    std::map<std::string, double> statusTotals;

    for (const auto& o : orders) {
        statusCounts[o.getStatus()]++;
        statusTotals[o.getStatus()] += o.getTotalAmount();
    }

    for (const auto& [status, count] : statusCounts) {
        oss << status << ": " << count << " orders, $"
            << std::fixed << std::setprecision(2) << statusTotals[status] << "\n";
    }

    return oss.str();
}