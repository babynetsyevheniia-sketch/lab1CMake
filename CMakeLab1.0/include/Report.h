#ifndef REPORT_H
#define REPORT_H

#include "Order.h"
#include <string>
#include <vector>
#include <memory>

// ============================================================
// Інтерфейс для звітів
// ============================================================
class Report {
public:
    virtual ~Report() = default;
    virtual std::string generate(const std::vector<Order>& orders) = 0;
    virtual std::string name() const = 0;
};

// ============================================================
// Конкретні звіти
// ============================================================
class SummaryReport : public Report {
public:
    std::string name() const override;
    std::string generate(const std::vector<Order>& orders) override;
};

class DetailedReport : public Report {
public:
    std::string name() const override;
    std::string generate(const std::vector<Order>& orders) override;
};

class CustomerReport : public Report {
public:
    std::string name() const override;
    std::string generate(const std::vector<Order>& orders) override;
};

class PaymentMethodReport : public Report {
public:
    std::string name() const override;
    std::string generate(const std::vector<Order>& orders) override;
};

class StatusReport : public Report {
public:
    std::string name() const override;
    std::string generate(const std::vector<Order>& orders) override;
};

// ============================================================
// ВИПРАВЛЕНО: Макрос для автоматичної реєстрації звітів
// ПРОБЛЕМА: Додавання нового типу вимагало змін у main()
// РІШЕННЯ: Кожен звіт реєструє себе сам
// ============================================================
#define REGISTER_REPORT(type, class_name) \
    namespace { \
        struct class_name##Registrar { \
            class_name##Registrar(); \
        }; \
        static class_name##Registrar global_##class_name##Registrar; \
    }

#endif // REPORT_H