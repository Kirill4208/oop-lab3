#ifndef BURN_H
#define BURN_H

#include "status.h"

class Burn : public Status {
    int damage_per_turn;
    int turns_left;

public:
    Burn(int damage, int turns);

    void on_apply(Robot& target);
    bool on_turn_end(Robot& target);
    int absorb_damage(int incoming_damage);
    bool merge(const Status& other);
    StatusType get_type() const;
    void write_state(std::ostream& output) const;
    int get_damage_per_turn() const;
    int get_turns_left() const;

    const char* get_name() const;
};

#endif
