#ifndef FACTORY_H
#define FACTORY_H

#include <vector>
#include "position.h"

class Field;

class Factory {
    Position point_left_up;
    unsigned int period;
    unsigned int moves_until_create;

public:
    Factory(Position position, unsigned int base_period);
    Position get_position() const;
    void reduction_moves(Field& field);
    void create_robot(Field& field);
    std::vector<Position> get_occupied_positions() const;
    unsigned int get_period() const;
    unsigned int get_moves_until_create() const;
    bool restore_moves_until_create(unsigned int value);
};

#endif
