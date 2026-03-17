#include "Logger.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <chrono>
#include <ctime>

// ============================================================
// ВИПРАВЛЕНО: Приватний конструктор
// ПРОБЛЕМА: Глобальні змінні ініціалізувалися до main()
// РІШЕННЯ: Єдиний файл відкривається при першому виклику instance()
// ============================================================
Logger::Logger() : currentLevel(LogLevel::INFO), debugEnabled(true) {
    logFile.open("system.log", std::ios::app);  // Єдиний файл логування
    if (!logFile.is_open()) {
        throw std::runtime_error("Cannot open log file");
    }
}

std::string Logger::levelToString(LogLevel level) {
    switch (level) {
    case LogLevel::ERROR:   return "ERROR";
    case LogLevel::WARNING: return "WARN";
    case LogLevel::INFO:    return "INFO";
    case LogLevel::DEBUG:   return "DEBUG";
    case LogLevel::AUDIT:   return "AUDIT";
    case LogLevel::STAT:    return "STAT";
    default:                 return "UNKNOWN";
    }
}

std::string Logger::currentTime() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);

    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

void Logger::writeToFile(LogLevel level, const std::string& message) {
    logFile << "[" << currentTime() << "] ["
        << levelToString(level) << "] "
        << message << std::endl;
}

// ============================================================
// Meyers Singleton
// ============================================================
Logger& Logger::instance() {
    static Logger logger;
    return logger;
}

// ============================================================
// ВИПРАВЛЕНО: Управління рівнями логування
// ПРОБЛЕМА: debugLog писав незалежно від налаштувань
// РІШЕННЯ: Централізоване управління з фільтрацією
// ============================================================
void Logger::setLogLevel(LogLevel level) {
    {
        std::lock_guard<std::mutex> lock(mutex);
        currentLevel = level;
    }
    info("Log level changed to " + levelToString(level));
}

void Logger::setDebugEnabled(bool enabled) {
    {
        std::lock_guard<std::mutex> lock(mutex);
        debugEnabled = enabled;
    }
    info(std::string("Debug mode ") + (enabled ? "enabled" : "disabled"));
}

LogLevel Logger::getCurrentLevel() const {
    std::lock_guard<std::mutex> lock(mutex);
    return currentLevel;
}

void Logger::error(const std::string& message) {
    if (static_cast<int>(LogLevel::ERROR) > static_cast<int>(currentLevel)) return;
    std::lock_guard<std::mutex> lock(mutex);
    writeToFile(LogLevel::ERROR, message);
}

void Logger::warning(const std::string& message) {
    if (static_cast<int>(LogLevel::WARNING) > static_cast<int>(currentLevel)) return;
    std::lock_guard<std::mutex> lock(mutex);
    writeToFile(LogLevel::WARNING, message);
}

void Logger::info(const std::string& message) {
    if (static_cast<int>(LogLevel::INFO) > static_cast<int>(currentLevel)) return;
    std::lock_guard<std::mutex> lock(mutex);
    writeToFile(LogLevel::INFO, message);
}

// ============================================================
// ВИПРАВЛЕНО: debugLog тепер через Logger з фільтрацією
// ПРОБЛЕМА: debugLog писав в окремий файл і в консоль
// РІШЕННЯ: Перевірка debugEnabled перед виводом
// ============================================================
void Logger::debug(const std::string& message) {
    if (static_cast<int>(LogLevel::DEBUG) > static_cast<int>(currentLevel)) return;
    if (!debugEnabled) return;

    std::lock_guard<std::mutex> lock(mutex);
    writeToFile(LogLevel::DEBUG, message);
    if (debugEnabled) {
        std::cout << "[DEBUG] " << message << std::endl;
    }
}

void Logger::audit(const std::string& action, const std::string& details) {
    if (static_cast<int>(LogLevel::AUDIT) > static_cast<int>(currentLevel)) return;
    std::lock_guard<std::mutex> lock(mutex);
    writeToFile(LogLevel::AUDIT, action + " | " + details);
}

void Logger::stats(const std::string& statName, double value) {
    if (static_cast<int>(LogLevel::STAT) > static_cast<int>(currentLevel)) return;
    std::lock_guard<std::mutex> lock(mutex);
    writeToFile(LogLevel::STAT, statName + "=" + std::to_string(value));
}