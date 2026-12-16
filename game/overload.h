#ifndef OVERLOAD_H
#define OVERLOAD_H

#include "status.h"

class Overload : public Status {
public:
    void on_apply(Robot& target);
    bool on_turn_end(Robot& target);
    int absorb_damage(int incoming_damage);
    bool merge(const Status& other);
    StatusType get_type() const;
    void write_state(std::ostream& output) const;

    const char* get_name() const;
};

#endif
