#ifndef EVENT_DISPATCHER_H
#define EVENT_DISPATCHER_H

#include <string>
#include <vector>
#include <map>
#include <functional>
#include <mutex>

// ============================================================
// ВИПРАВЛЕНО: Правильний Observer патерн (Singleton)
// ПРОБЛЕМА: g_orderEventListeners як глобальна змінна
// РІШЕННЯ: EventDispatcher з підтримкою типів подій
// ============================================================
class EventDispatcher {
private:
    std::map<std::string, std::vector<std::function<void(const std::string&)>>> listeners;
    std::mutex mutex;

    EventDispatcher() = default;

public:
    EventDispatcher(const EventDispatcher&) = delete;
    EventDispatcher& operator=(const EventDispatcher&) = delete;

    static EventDispatcher& instance();

    void subscribe(const std::string& eventType, std::function<void(const std::string&)> listener);
    void dispatch(const std::string& eventType, const std::string& eventData = "");
};

#endif // EVENT_DISPATCHER_H