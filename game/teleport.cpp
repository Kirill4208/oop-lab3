#include "teleport.h"
#include "robot.h"
#include "field.h"
#include "position.h"
#include <cstdlib>
#include <ostream>

Teleport::Teleport(int cost) : energy_cost(cost) {}

void Teleport::upgrade() {
    if (energy_cost > 2) {
        energy_cost -= 2;
    }
}

bool Teleport::use(Robot& user, Field& field, Position target) {
    if (user.get_energy() < energy_cost) return false;
    if (std::abs(user.get_position().x - target.x) > 5 || std::abs(user.get_position().y - target.y) > 5) return false;
    if (!field.is_inside(target) || !field.get_cell(target).is_passable() || field.get_robot_at(target) != nullptr) return false;
    
    user.set_position(target);
    user.change_energy(-energy_cost);
    field.move_robot_link(&user, target);
    field.get_cell(target).apply_status_to(user);
    return true;
}

AbilityType Teleport::get_type() const {
    return AbilityType::Teleport;
}

int Teleport::get_energy_cost() const {
    return energy_cost;
}

const char* Teleport::get_name() const {
    return "Teleport";
}

void Teleport::write_state(std::ostream& output) const {
    output << static_cast<int>(get_type()) << ' ' << energy_cost << " 0 0\n";
}
