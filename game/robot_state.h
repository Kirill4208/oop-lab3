#ifndef ROBOT_STATE_H
#define ROBOT_STATE_H

#include "position.h"
#include "faction.h"

struct RobotState {
    unsigned int health;
    unsigned int max_health;
    unsigned int attack;
    unsigned int energy;
    unsigned int max_energy;
    unsigned int experience;
    unsigned int experience_to_rank;
    unsigned int rank;
    unsigned int unspent_ranks;
    Faction faction;
    Position position;
    unsigned int speed;
    unsigned int max_speed;
};

#endif
