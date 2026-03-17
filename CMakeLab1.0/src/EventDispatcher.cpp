#include "EventDispatcher.h"
#include "Logger.h"

EventDispatcher& EventDispatcher::instance() {
    static EventDispatcher dispatcher;
    return dispatcher;
}

void EventDispatcher::subscribe(const std::string& eventType, std::function<void(const std::string&)> listener) {
    {
        std::lock_guard<std::mutex> lock(mutex);
        listeners[eventType].push_back(listener);
    }
    Logger::instance().debug("Subscribed to event: " + eventType);
}

// ============================================================
// ¬»ѕ–ј¬Ћ≈Ќќ: Ѕезпечна в≥дправка под≥й
// ѕ–ќЅЋ≈ћј: notifyOrderEvent викликав слухач≥в п≥д м'ютексом
// –≤Ў≈ЌЌя:  оп≥юЇмо слухач≥в, зв≥льн€Їмо м'ютекс, пот≥м викликаЇмо
// ============================================================
void EventDispatcher::dispatch(const std::string& eventType, const std::string& eventData) {
    std::vector<std::function<void(const std::string&)>> currentListeners;

    {
        std::lock_guard<std::mutex> lock(mutex);
        auto it = listeners.find(eventType);
        if (it != listeners.end()) {
            currentListeners = it->second;
        }
    }

    for (auto& listener : currentListeners) {
        try {
            listener(eventData);
        }
        catch (const std::exception& e) {
            Logger::instance().error("Listener error for event " + eventType + ": " + e.what());
        }
    }

    Logger::instance().debug("Event dispatched: " + eventType);
}