#include <iostream>

#include "EventBus.h"
#include "Event.h"

int main() {
    EventBus bus;

    int hp = 30;

    EventBus::Subscription self;

    // Handler 1: la Score crește hp
    auto healApplySub = bus.subscribe<HealEvent>([&](const HealEvent& e) {
        hp += e.amount;
    });

    self = bus.subscribe<HealEvent>([&](const HealEvent& e){
        std::cout << "SELF handler called\n";
        self.unsubscribe();
    });

    // Handler 2: la Damage scade hp
    auto dmgApplySub = bus.subscribe<DamageEvent>([&](const DamageEvent& e) {
        hp -= e.amount;
    });

    // Handler 3: Logger (for both)
    auto healLogSub = bus.subscribe<HealEvent>([&](const HealEvent& e) {
        std::cout << "[Heal + " << e.amount << "] hp = " << hp << "\n";
    });
    auto dmgLogSub = bus.subscribe<DamageEvent>([&](const DamageEvent& e) {
        std::cout << "[Damage - " << e.amount << "] hp = " <<  hp << "\n";
    });

    bus.emit(HealEvent{20});
    bus.emit(DamageEvent{15});

    healLogSub.unsubscribe();
    dmgLogSub.unsubscribe();

    bus.emit(HealEvent{10});
    bus.emit(DamageEvent{3});

    std::cout << "Final hp: " << hp << "\n";
}
