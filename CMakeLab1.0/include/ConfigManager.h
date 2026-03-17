#ifndef CONFIG_MANAGER_H
#define CONFIG_MANAGER_H

#include <string>
#include <map>
#include <mutex>

// ============================================================
// ВИПРАВЛЕНО: Централізоване управління конфігурацією (Singleton)
// ПРОБЛЕМА: Магічні числа розкидані по всьому коду
// РІШЕННЯ: Єдине джерело конфігурації
// ============================================================
class ConfigManager {
private:
    std::map<std::string, std::string> config;
    std::mutex mutex;

    ConfigManager();  // Приватний конструктор

public:
    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;

    static ConfigManager& instance();

    std::string getString(const std::string& key, const std::string& defaultValue = "");
    int getInt(const std::string& key, int defaultValue = 0);
    double getDouble(const std::string& key, double defaultValue = 0.0);
    bool getBool(const std::string& key, bool defaultValue = false);

    void setConfig(const std::string& key, const std::string& value);
};

#endif // CONFIG_MANAGER_H