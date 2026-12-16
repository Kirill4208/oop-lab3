#include "burn.h"
#include "robot.h"
#include <ostream>

Burn::Burn(int damage, int turns) : damage_per_turn(damage), turns_left(turns) {}

void Burn::on_apply(Robot& target) {}

bool Burn::on_turn_end(Robot& target) {
    target.change_health(-damage_per_turn);
    turns_left--;

    if (turns_left <= 0) {
        return true;
    }
    return false;
}

int Burn::absorb_damage(int incoming_damage) {
    return incoming_damage;
}

bool Burn::merge(const Status& other) {
    const Burn* same = dynamic_cast<const Burn*>(&other);
    if (same) { turns_left += same->turns_left; return true; }
    return false;
}

StatusType Burn::get_type() const {
    return StatusType::Burn;
}

int Burn::get_damage_per_turn() const {
    return damage_per_turn;
}

int Burn::get_turns_left() const {
    return turns_left;
}

const char* Burn::get_name() const {
    return "Burn";
}

void Burn::write_state(std::ostream& output) const {
    output << static_cast<int>(get_type()) << ' ' << damage_per_turn << ' ' << turns_left << '\n';
}
