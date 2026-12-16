#ifndef BOT_H
#define BOT_H

#include "robot.h"

class Bot : public Robot {
public:
    Bot(Position position, Faction faction_value, bool give_ability = true);
};

#endif
