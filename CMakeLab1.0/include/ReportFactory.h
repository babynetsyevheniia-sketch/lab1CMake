#ifndef REPORT_FACTORY_H
#define REPORT_FACTORY_H

#include "Report.h"
#include <string>
#include <map>
#include <functional>
#include <memory>

// ============================================================
// ВИПРАВЛЕНО: Самореєструюча фабрика (Factory Method)
// ПРОБЛЕМА: Величезний if/else в createReport()
// РІШЕННЯ: Кожен звіт реєструє себе сам через макрос
// ============================================================
class ReportFactory {
private:
    std::map<std::string, std::function<std::unique_ptr<Report>()>> creators;

    ReportFactory() = default;

public:
    ReportFactory(const ReportFactory&) = delete;
    ReportFactory& operator=(const ReportFactory&) = delete;

    static ReportFactory& instance();

    void registerReport(const std::string& type, std::function<std::unique_ptr<Report>()> creator);

    // ВИПРАВЛЕНО: Кидає виняток замість nullptr
    std::unique_ptr<Report> createReport(const std::string& type);

    std::vector<std::string> getAvailableTypes() const;
};

#endif // REPORT_FACTORY_H