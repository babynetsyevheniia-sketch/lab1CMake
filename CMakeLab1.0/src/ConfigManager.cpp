#include "ConfigManager.h"
#include "Logger.h"
#include <algorithm>
#include <cctype>

// ============================================================
// ВИПРАВЛЕНО: Конфігурація за замовчуванням
// ПРОБЛЕМА: LOG_FILE_1, LOG_FILE_2, DEFAULT_TAX_RATE, SHIPPING_FEE_BASE
// РІШЕННЯ: Всі параметри в одному місці
// ============================================================
ConfigManager::ConfigManager() {
    config["log_file"] = "system.log";
    config["report_dir"] = "./reports/";
    config["debug_mode"] = "true";
    config["tax_rate"] = "0.20";
    config["shipping_fee"] = "10.0";
    config["log_level"] = "info";
}

ConfigManager& ConfigManager::instance() {
    static ConfigManager config;
    return config;
}

std::string ConfigManager::getString(const std::string& key, const std::string& defaultValue) {
    std::lock_guard<std::mutex> lock(mutex);
    auto it = config.find(key);
    return (it != config.end()) ? it->second : defaultValue;
}

int ConfigManager::getInt(const std::string& key, int defaultValue) {
    std::string val = getString(key);
    if (val.empty()) return defaultValue;
    try {
        return std::stoi(val);
    }
    catch (...) {
        return defaultValue;
    }
}

double ConfigManager::getDouble(const std::string& key, double defaultValue) {
    std::string val = getString(key);
    if (val.empty()) return defaultValue;
    try {
        return std::stod(val);
    }
    catch (...) {
        return defaultValue;
    }
}

bool ConfigManager::getBool(const std::string& key, bool defaultValue) {
    std::string val = getString(key);
    if (val.empty()) return defaultValue;
    std::transform(val.begin(), val.end(), val.begin(), ::tolower);
    return val == "true" || val == "1" || val == "yes";
}

void ConfigManager::setConfig(const std::string& key, const std::string& value) {
    {
        std::lock_guard<std::mutex> lock(mutex);
        config[key] = value;
    }
    Logger::instance().info("Config updated: " + key + "=" + value);
}