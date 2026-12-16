#ifndef STATUS_H
#define STATUS_H

class Robot;
#include <iosfwd>

enum class StatusType {
    Slow,
    Burn,
    Shield,
    Overload
};

class Status {
public:
    virtual ~Status() {}

    virtual void on_apply(Robot& target) = 0;
    virtual bool on_turn_end(Robot& target) = 0;
    virtual int absorb_damage(int incoming_damage) = 0;
    virtual const char* get_name() const = 0;
    virtual bool merge(const Status& other) = 0;
    virtual StatusType get_type() const = 0;
    virtual void write_state(std::ostream& output) const = 0;
};

#endif
