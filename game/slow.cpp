#include "slow.h"
#include "robot.h"
#include <ostream>

Slow::Slow(int turns) : turns_left(turns) {}

void Slow::on_apply(Robot& target) {}

bool Slow::on_turn_end(Robot& target) {
    turns_left--;
    if (turns_left <= 0) {
        return true;
    }
    return false;
}

int Slow::absorb_damage(int incoming_damage) {
    return incoming_damage;
}

bool Slow::merge(const Status& other) {
    const Slow* same = dynamic_cast<const Slow*>(&other);
    if (same) { turns_left += same->turns_left; return true; }
    return false;
}

StatusType Slow::get_type() const {
    return StatusType::Slow;
}

int Slow::get_turns_left() const {
    return turns_left;
}

const char* Slow::get_name() const {
    return "Slow";
}

void Slow::write_state(std::ostream& output) const {
    output << static_cast<int>(get_type()) << ' ' << turns_left << " 0\n";
}
