#include "overload.h"
#include <ostream>

void Overload::on_apply(Robot& target) {}

bool Overload::on_turn_end(Robot& target) {
    return false; 
}

int Overload::absorb_damage(int incoming_damage) {
    return incoming_damage;
}

bool Overload::merge(const Status& other) {
    return dynamic_cast<const Overload*>(&other) != nullptr;
}

StatusType Overload::get_type() const {
    return StatusType::Overload;
}

const char* Overload::get_name() const {
    return "Overload";
}

void Overload::write_state(std::ostream& output) const {
    output << static_cast<int>(get_type()) << " 0 0\n";
}
