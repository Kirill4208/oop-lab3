#include "heal.h"
#include "robot.h"
#include "shield.h"
#include "field.h"
#include <ostream>

Heal::Heal(int amount, int cost) : heal_amount(amount), energy_cost(cost) {}

void Heal::upgrade() {
    heal_amount += 15;
}

bool Heal::use(Robot& user, Field& field, Position target) {
    if (user.get_energy() < energy_cost) {
        return false;
    }

    user.change_energy(-energy_cost);

    int health_before = user.get_health();
    user.change_health(heal_amount);
    int health_after = user.get_health();

    int actual_heal = health_after - health_before;
    int overheal = heal_amount - actual_heal;

    if (overheal > 0) {
        user.add_status(new Shield(overheal));
    }

    return true;
}

AbilityType Heal::get_type() const {
    return AbilityType::Heal;
}

int Heal::get_heal_amount() const {
    return heal_amount;
}

int Heal::get_energy_cost() const {
    return energy_cost;
}

const char* Heal::get_name() const {
    return "Heal";
}

void Heal::write_state(std::ostream& output) const {
    output << static_cast<int>(get_type()) << ' ' << heal_amount << ' ' << energy_cost << " 0\n";
}
