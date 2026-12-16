#include "shield.h"
#include "robot.h" 
#include <ostream>

Shield::Shield(int amount) : shield_amount(amount) {}

void Shield::on_apply(Robot& target) {}

bool Shield::on_turn_end(Robot& target) {
    if (shield_amount <= 0) {
        return true; 
    }
    return false;
}

int Shield::absorb_damage(int incoming_damage) {
    if (shield_amount >= incoming_damage) {
        shield_amount -= incoming_damage;
        return 0;
    } else {
        int remaining_damage = incoming_damage - shield_amount;
        shield_amount = 0;
        return remaining_damage;
    }
}

bool Shield::merge(const Status& other) {
    const Shield* same = dynamic_cast<const Shield*>(&other);
    if (same) { shield_amount += same->shield_amount; return true; }
    return false;
}

StatusType Shield::get_type() const {
    return StatusType::Shield;
}

int Shield::get_shield_amount() const {
    return shield_amount;
}

const char* Shield::get_name() const {
    return "Shield";
}

void Shield::write_state(std::ostream& output) const {
    output << static_cast<int>(get_type()) << ' ' << shield_amount << " 0\n";
}
