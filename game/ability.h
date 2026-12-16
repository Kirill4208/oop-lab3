#ifndef ABILITY_H
#define ABILITY_H

#include "position.h"
#include <iosfwd>

class Robot;
class Field;

enum class AbilityType {
    SplashAttack,
    RangedAttack,
    Heal,
    Teleport
};

class Ability {
public:
    virtual ~Ability() {}

    virtual bool use(Robot& user, Field& field, Position target) = 0;
    virtual void upgrade() = 0;
    virtual bool needs_target() const = 0;
    virtual int get_range() const = 0;
    virtual const char* get_name() const = 0;
    virtual AbilityType get_type() const = 0;
    virtual void write_state(std::ostream& output) const = 0;
};

#endif
