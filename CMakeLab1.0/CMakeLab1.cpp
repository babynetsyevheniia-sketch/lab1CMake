// ============================================================
// LAB 01 — Варіант 2: Головний файл програми
// ВИПРАВЛЕНО: Всі глобальні змінні замінені на Singleton
// ВИПРАВЛЕНО: Додана підтримка командного рядка
// ВИПРАВЛЕНО: Звіти створюються через Factory без змін у main()
// ВИПРАВЛЕНО: debugLog тепер через Logger::debug() з фільтрацією
// ============================================================

#include "include/Logger.h"
#include "include/ConfigManager.h"
#include "include/EventDispatcher.h"
#include "include/CommandLineParser.h"
#include "include/Order.h"
#include "include/ReportFactory.h"
#include "include/OrderProcessor.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <memory>
#include <fstream>

int main(int argc, char* argv[]) {
    try {
        // Парсинг аргументів командного рядка
        CommandLineParser::parse(argc, argv);

        auto& logger = Logger::instance();
        auto& config = ConfigManager::instance();
        auto& dispatcher = EventDispatcher::instance();
        auto& reportFactory = ReportFactory::instance();

        // Налаштування з конфігурації
        if (config.getBool("debug_mode", true)) {
            logger.setDebugEnabled(true);
        }

        // Встановлення рівня логування з конфігу
        std::string logLevel = config.getString("log_level", "info");
        if (logLevel == "error") logger.setLogLevel(LogLevel::ERROR);
        else if (logLevel == "warning") logger.setLogLevel(LogLevel::WARNING);
        else if (logLevel == "info") logger.setLogLevel(LogLevel::INFO);
        else if (logLevel == "debug") logger.setLogLevel(LogLevel::DEBUG);

        logger.info("System started");
        logger.audit("SYSTEM_START", "log_level=" + std::to_string(static_cast<int>(logger.getCurrentLevel())));

        // Демонстрація різних рівнів логування
        logger.error("This is an ERROR message (always shown)");
        logger.warning("This is a WARNING message");
        logger.info("This is an INFO message");
        logger.debug("This is a DEBUG message (can be disabled)");
        logger.audit("TEST_AUDIT", "test details");
        logger.stats("test_stat", 42.0);

        // Підписка на події
        dispatcher.subscribe("order_processed", [](const std::string& data) {
            Logger::instance().debug("Event received: " + data);
            });

        dispatcher.subscribe("order_shipped", [](const std::string& data) {
            Logger::instance().debug("Event received: " + data);
            });

        // Створення тестових замовлень
        std::vector<Order> orders;
        orders.emplace_back(1, "Alice Smith", 150.00,
            std::vector<std::string>{"Widget A", "Widget B"},
            "credit_card", false);
        orders.emplace_back(2, "Bob Jones", 320.50,
            std::vector<std::string>{"Gadget X"},
            "bank_transfer", true);
        orders.emplace_back(3, "Carol White", 89.99,
            std::vector<std::string>{"Doohickey", "Thingamajig", "Whatsit"},
            "cash", false);
        orders.emplace_back(4, "Dave Brown", 450.00,
            std::vector<std::string>{"Premium Package"},
            "credit_card", true);
        orders.emplace_back(5, "Eve Davis", 275.25,
            std::vector<std::string>{"Multi Items A", "Multi Items B", "Multi Items C"},
            "bank_transfer", false);

        // Обробка замовлень
        OrderProcessor processor;

        for (auto& order : orders) {
            if (processor.processOrder(order)) {
                logger.info("Order " + std::to_string(order.getId()) + " processed successfully");
            }
        }

        // Відправка та доставка
        processor.shipOrder(orders[0]);
        processor.shipOrder(orders[2]);
        processor.deliverOrder(orders[0]);

        // Генерація звітів (без змін у main() при додаванні нових типів!)
        std::cout << "\n=== Generating Reports ===\n";

        auto reportTypes = reportFactory.getAvailableTypes();
        for (const auto& type : reportTypes) {
            try {
                auto report = reportFactory.createReport(type);
                std::string content = report->generate(orders);
                std::cout << content << "\n";
                logger.info("Generated report: " + type);

                // Збереження звіту у файл
                std::string reportDir = config.getString("report_dir", "./");
                std::ofstream reportFile(reportDir + type + "_report.txt");
                if (reportFile.is_open()) {
                    reportFile << content;
                    reportFile.close();
                }
            }
            catch (const std::exception& e) {
                logger.error("Report generation failed: " + std::string(e.what()));
            }
        }

        // Спроба створити невідомий тип (кине виняток)
        try {
            std::cout << "\n=== Testing unknown report type ===\n";
            auto badReport = reportFactory.createReport("unknown");
        }
        catch (const std::exception& e) {
            logger.error("Expected error: " + std::string(e.what()));
            std::cout << "Caught expected exception: " << e.what() << "\n";
        }

        // Демонстрація вимкнення DEBUG
        std::cout << "\n=== Disabling DEBUG mode ===\n";
        logger.setDebugEnabled(false);
        logger.debug("This DEBUG message will NOT appear in logs");
        logger.info("But INFO messages still appear");

        // Статистика
        std::cout << "\n=== Statistics ===\n";
        std::cout << "Total orders processed: " << processor.getTotalProcessed() << "\n";
        std::cout << "Total revenue: $" << std::fixed << std::setprecision(2)
            << processor.getTotalRevenue() << "\n";

        logger.info("System shutdown");
        logger.audit("SYSTEM_END", "normal_shutdown");

        std::cout << "\nDone. Check system.log for details.\n";
        std::cout << "All log messages now go through a single Logger with level filtering!\n";

    }
    catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}