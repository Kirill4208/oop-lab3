#ifndef SLOW_H
#define SLOW_H

#include "status.h"

class Slow : public Status {
    int turns_left;

public:
    Slow(int turns = 1);

    void on_apply(Robot& target);
    bool on_turn_end(Robot& target);
    int absorb_damage(int incoming_damage);
    bool merge(const Status& other);
    StatusType get_type() const;
    void write_state(std::ostream& output) const;
    int get_turns_left() const;
    
    const char* get_name() const;
};

#endif
