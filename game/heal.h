#ifndef HEAL_H
#define HEAL_H

#include "ability.h"

class Heal : public Ability {
    int heal_amount;
    int energy_cost;

public:
    Heal(int amount, int cost);

    bool use(Robot& user, Field& field, Position target);
    void upgrade();
    bool needs_target() const { return false; }
    int get_range() const { return 0; }
    AbilityType get_type() const;
    void write_state(std::ostream& output) const;
    int get_heal_amount() const;
    int get_energy_cost() const;

    const char* get_name() const;
};

#endif
