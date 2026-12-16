#ifndef RANGED_ATTACK_H
#define RANGED_ATTACK_H

#include "ability.h"

class RangedAttack : public Ability {
    int damage;
    int energy_cost;
    int range;

public:
    RangedAttack(int dmg, int cost, int rng = 3);

    bool use(Robot& user, Field& field, Position target);
    void upgrade();
    bool needs_target() const { return true; }
    int get_range() const { return range; }
    const char* get_name() const;
    AbilityType get_type() const;
    void write_state(std::ostream& output) const;
    int get_damage() const;
    int get_energy_cost() const;
};

#endif
