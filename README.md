# Modern C++ EventBus (Observer Pattern)

A lightweight and generic Event System (Observer Pattern) implemented in Modern C++20.

This project provides a type-safe EventBus with:

- Generic event subscription using templates
- RAII-based Subscription tokens (automatic unsubscribe)
- Safe event emission (supports self-unsubscribe during emit)
- Minimal overhead using STL only

---

## ✨ Features

- subscribe<Event>(handler)
- emit(Event)
- Automatic unsubscribe via RAII
- Multiple handlers per event type
- Works with any custom event struct
- No inheritance / no virtual functions
- Header-only templates + clean implementation

---

## 📂 Project Structure

cpp-eventbus-raii/
├─ include/
│ ├─ Event.h
│ └─ EventBus.h
├─ src/
│ └─ EventBus.cpp
├─ examples/
│ └─ main.cpp
├─ README.md
├─ LICENSE
└─ CMakeLists.txt


---

## 🚀 Build & Run

### Using CMake

```bash
mkdir build
cd build
cmake ..
cmake --build .
Run:

./demo
(Windows: demo.exe)

🧠 Example Usage
EventBus bus;

int hp = 30;

auto healSub = bus.subscribe<HealEvent>([&](const HealEvent& e){
    hp += e.amount;
});

auto logSub = bus.subscribe<HealEvent>([&](const HealEvent& e){
    std::cout << "Heal: " << e.amount << "\n";
});

bus.emit(HealEvent{20});
⚙️ Design Notes
Events are simple data structures (no base class)

Handlers are stored using type-erasure

Emission uses snapshot copying to avoid iterator invalidation

Subscription tokens manage lifetime safely