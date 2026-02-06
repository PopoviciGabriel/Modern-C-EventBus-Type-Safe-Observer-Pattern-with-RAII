#include "EventBus.h"

EventBus::Subscription::Subscription(EventBus* b, std::type_index t, std::uint64_t i)
    : bus(b), type(t), id(i) {}

EventBus::Subscription::~Subscription() {
    unsubscribe();
}

EventBus::Subscription::Subscription(Subscription&& other) noexcept
    : bus(other.bus), type(other.type), id(other.id)
{
    other.bus = nullptr;
    other.type = typeid(void);
    other.id = 0;
}

EventBus::Subscription& EventBus::Subscription::operator=(Subscription&& other) noexcept {
    if (this != &other) {
        unsubscribe();
        bus = other.bus;
        type = other.type;
        id = other.id;
        other.bus = nullptr;
        other.type = typeid(void);
        other.id = 0;
    }
    return *this;
}

void EventBus::Subscription::unsubscribe() {
    if (!bus) return;
    bus->unsubscribe(type, id);
    bus = nullptr;
    type = typeid(void);
    id = 0;
}

void EventBus::unsubscribe(std::type_index type, std::uint64_t id) {
    auto it = handlers.find(type);
    if (it == handlers.end()) return;

    auto& vec = it->second;
    vec.erase(
        std::remove_if(vec.begin(), vec.end(),
            [&](const Entry& e){ return e.id == id; }),
        vec.end()
    );
}
