#ifndef SHIELD_H
#define SHIELD_H

#include "status.h"

class Shield : public Status {
    int shield_amount;

public:
    Shield(int amount);

    void on_apply(Robot& target);
    bool on_turn_end(Robot& target);
    int absorb_damage(int incoming_damage);
    bool merge(const Status& other);
    StatusType get_type() const;
    void write_state(std::ostream& output) const;
    int get_shield_amount() const;

    const char* get_name() const;
};

#endif
