#ifndef MANAGER_H
#define MANAGER_H

#include "position.h"

class Robot;
class Field;

class Manager {
public:
    bool move_robot(Robot* robot, Position target, Field& field);
    void move_bot(Robot& robot, Field& field);
    void move_all_robots(Field& field);
    void move_factories(Field& field);
    void remove_dead(Field& field);

private:
    Position find_move_for(Robot& robot, Field& field);
};

#endif
