#ifndef TELEPORT_H
#define TELEPORT_H

#include "ability.h"

class Teleport : public Ability {
    int energy_cost;

public:
    Teleport(int cost);

    bool use(Robot& user, Field& field, Position target);
    void upgrade();
    bool needs_target() const { return true; }
    int get_range() const { return 5; }
    AbilityType get_type() const;
    void write_state(std::ostream& output) const;
    int get_energy_cost() const;

    const char* get_name() const;
};

#endif
