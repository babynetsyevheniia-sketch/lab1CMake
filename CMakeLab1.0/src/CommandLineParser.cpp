#include "CommandLineParser.h"
#include "Logger.h"
#include <iostream>
#include <string>
#include <cstdlib>

// ============================================================
// ВИПРАВЛЕНО: Підтримка командного рядка
// ПРОБЛЕМА: debugLog не можна було вимкнути без зміни коду
// РІШЕННЯ: Аргументи --debug on/off та --log-level
// ============================================================
void CommandLineParser::parse(int argc, char* argv[]) {
    auto& logger = Logger::instance();

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--log-level" || arg == "-l") {
            if (i + 1 < argc) {
                std::string level = argv[++i];
                if (level == "error") logger.setLogLevel(LogLevel::ERROR);
                else if (level == "warning") logger.setLogLevel(LogLevel::WARNING);
                else if (level == "info") logger.setLogLevel(LogLevel::INFO);
                else if (level == "debug") logger.setLogLevel(LogLevel::DEBUG);
                else if (level == "audit") logger.setLogLevel(LogLevel::AUDIT);
                else if (level == "stat") logger.setLogLevel(LogLevel::STAT);
            }
        }
        else if (arg == "--debug" || arg == "-d") {
            if (i + 1 < argc) {
                std::string val = argv[++i];
                logger.setDebugEnabled(val == "on" || val == "true" || val == "1");
            }
        }
        else if (arg == "--help" || arg == "-h") {
            std::cout << "Usage: " << argv[0] << " [options]\n"
                << "Options:\n"
                << "  --log-level, -l <level>  Set log level (error/warning/info/debug/audit/stat)\n"
                << "  --debug, -d <on/off>     Enable/disable debug output\n"
                << "  --help, -h               Show this help\n";
            exit(0);
        }
    }
}