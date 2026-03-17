#ifndef LOGGER_H
#define LOGGER_H

#include "LogLevel.h"
#include <string>
#include <fstream>
#include <mutex>

// ============================================================
// ВИПРАВЛЕНО: Правильний Meyers Singleton з рівнями логування
// ПРОБЛЕМА: 5 різних функцій логування, глобальні дескриптори
// РІШЕННЯ: Єдиний Logger з потокобезпекою та фільтрацією рівнів
// ============================================================
class Logger {
private:
    std::ofstream logFile;           // Єдиний файловий дескриптор
    mutable std::mutex mutex;        // Для потокобезпеки
    LogLevel currentLevel;            // Поточний рівень логування
    bool debugEnabled;                // Перемикач DEBUG режиму

    // Приватний конструктор (Singleton!)
    Logger();

    std::string levelToString(LogLevel level);
    std::string currentTime();
    void writeToFile(LogLevel level, const std::string& message);

public:
    // Заборона копіювання (Singleton!)
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    // Meyers Singleton (потокобезпечний з C++11)
    static Logger& instance();

    // Управління логуванням
    void setLogLevel(LogLevel level);
    void setDebugEnabled(bool enabled);
    LogLevel getCurrentLevel() const;

    // Методи логування для різних рівнів
    void error(const std::string& message);
    void warning(const std::string& message);
    void info(const std::string& message);
    void debug(const std::string& message);   // Заміна debugLog()
    void audit(const std::string& action, const std::string& details);  // Заміна auditLog()
    void stats(const std::string& statName, double value);  // Заміна statsLog()
};

#endif // LOGGER_H