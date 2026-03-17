#include "ReportFactory.h"
#include "Logger.h"
#include <stdexcept>

ReportFactory& ReportFactory::instance() {
    static ReportFactory factory;
    return factory;
}

void ReportFactory::registerReport(const std::string& type, std::function<std::unique_ptr<Report>()> creator) {
    creators[type] = creator;
    Logger::instance().debug("Registered report type: " + type);
}

// ============================================================
// ВИПРАВЛЕНО: createReport кидає виняток замість nullptr
// ПРОБЛЕМА: У старому коді повертала nullptr, main() не перевіряв
// РІШЕННЯ: Виняток для невідомого типу
// ============================================================
std::unique_ptr<Report> ReportFactory::createReport(const std::string& type) {
    auto it = creators.find(type);
    if (it != creators.end()) {
        Logger::instance().debug("Creating report: " + type);
        return it->second();
    }
    throw std::runtime_error("Unknown report type: " + type);
}

std::vector<std::string> ReportFactory::getAvailableTypes() const {
    std::vector<std::string> types;
    for (const auto& [type, _] : creators) {
        types.push_back(type);
    }
    return types;
}

// ============================================================
// Автоматична реєстрація звітів
// ============================================================
namespace {
    struct SummaryReportRegistrar {
        SummaryReportRegistrar() {
            ReportFactory::instance().registerReport("summary",
                []() { return std::make_unique<SummaryReport>(); });
        }
    } global_SummaryReportRegistrar;

    struct DetailedReportRegistrar {
        DetailedReportRegistrar() {
            ReportFactory::instance().registerReport("detailed",
                []() { return std::make_unique<DetailedReport>(); });
        }
    } global_DetailedReportRegistrar;

    struct CustomerReportRegistrar {
        CustomerReportRegistrar() {
            ReportFactory::instance().registerReport("customer",
                []() { return std::make_unique<CustomerReport>(); });
        }
    } global_CustomerReportRegistrar;

    struct PaymentMethodReportRegistrar {
        PaymentMethodReportRegistrar() {
            ReportFactory::instance().registerReport("payment",
                []() { return std::make_unique<PaymentMethodReport>(); });
        }
    } global_PaymentMethodReportRegistrar;

    struct StatusReportRegistrar {
        StatusReportRegistrar() {
            ReportFactory::instance().registerReport("status",
                []() { return std::make_unique<StatusReport>(); });
        }
    } global_StatusReportRegistrar;
}