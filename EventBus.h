#pragma once

#include <cstdint>
#include <vector>
#include <functional>
#include <unordered_map>
#include <typeindex>
#include <algorithm>
#include <memory>
#include <utility>
#include <type_traits>
#include <functional> // std::invoke

class EventBus {
public:
    // Token RAII
    class Subscription {
    private:
        EventBus* bus = nullptr;
        std::type_index type = typeid(void);
        std::uint64_t id = 0;

    public:
        Subscription() = default;
        Subscription(EventBus* b, std::type_index t, std::uint64_t i);

        ~Subscription();

        // Copy interzis
        Subscription(const Subscription&) = delete;
        Subscription& operator=(const Subscription&) = delete;

        // Move
        Subscription(Subscription&& other) noexcept;
        Subscription& operator=(Subscription&& other) noexcept;

        void unsubscribe();
    };

private:
    struct Entry {
        std::uint64_t id;
        std::function<void(const void*)> handler;
    };

    std::unordered_map<std::type_index, std::vector<Entry>> handlers;
    std::uint64_t nextId = 1;

    // non-template => in .cpp
    void unsubscribe(std::type_index type, std::uint64_t id);

public:
    // subscribe ergonomic (acceptă orice callable: lambda, functor, function pointer)
    template<typename Event, typename F>
    Subscription subscribe(F&& fn) {
        using Fn = std::decay_t<F>;
        static_assert(std::is_invocable_v<Fn&, const Event&>,
                      "Handler-ul trebuie sa poata fi apelat ca: fn(const Event&)");

        const std::uint64_t id = nextId++;
        auto key = std::type_index(typeid(Event));

        // Facem handler-ul copyable pentru std::function, chiar daca Fn nu e copyable
        auto sp = std::make_shared<Fn>(std::forward<F>(fn));

        auto wrapper = [sp](const void* ev) {
            std::invoke(*sp, *static_cast<const Event*>(ev));
        };

        handlers[key].push_back(Entry{id, std::move(wrapper)});
        return Subscription{this, key, id};
    }

    template<typename Event>
    void emit(const Event& e) const {
        auto key = std::type_index(typeid(Event));
        auto it = handlers.find(key);
        if (it == handlers.end()) return;

        auto snapshot = it->second; // safe dacă se face unsubscribe în timpul emit
        for (const auto& entry : snapshot) {
            entry.handler(&e);
        }
    }
};
