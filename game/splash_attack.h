#ifndef SPLASH_ATTACK_H
#define SPLASH_ATTACK_H

#include "ability.h"

class SplashAttack : public Ability {
    int damage;
    int energy_cost;
    int radius;

public:
    SplashAttack(int dmg, int cost, int rng = 1);

    bool use(Robot& user, Field& field, Position target);
    void upgrade();
    bool needs_target() const;
    int get_range() const;
    const char* get_name() const;
    AbilityType get_type() const;
    void write_state(std::ostream& output) const;
    int get_damage() const;
    int get_energy_cost() const;
    int get_radius() const;
};

#endif
