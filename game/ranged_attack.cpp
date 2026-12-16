#include "ranged_attack.h"
#include "robot.h"
#include "field.h"
#include "burn.h"
#include <cstdlib>
#include <ostream>

RangedAttack::RangedAttack(int dmg, int cost, int rng) : damage(dmg), energy_cost(cost), range(rng) {}

void RangedAttack::upgrade() {
    damage += 10;
}

bool RangedAttack::use(Robot& user, Field& field, Position target) {
    if (user.get_energy() < energy_cost) return false;
    if (std::abs(user.get_position().x - target.x) > range || std::abs(user.get_position().y - target.y) > range)
        return false;
    Robot* enemy = field.get_robot_at(target);
    if (enemy != nullptr && user.is_hostile_to(*enemy)) {
        user.change_energy(-energy_cost);
        enemy->change_health(-damage);
        enemy->add_status(new Burn(5, 3)); 
        return true; 
    }
    return false;
}

const char* RangedAttack::get_name() const {
    return "Ranged Attack";
}

AbilityType RangedAttack::get_type() const {
    return AbilityType::RangedAttack;
}

int RangedAttack::get_damage() const {
    return damage;
}

int RangedAttack::get_energy_cost() const {
    return energy_cost;
}

void RangedAttack::write_state(std::ostream& output) const {
    output << static_cast<int>(get_type()) << ' ' << damage << ' ' << energy_cost << ' ' << range << '\n';
}
