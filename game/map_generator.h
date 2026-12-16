#ifndef MAP_GENERATOR_H
#define MAP_GENERATOR_H

#include "position.h"

class Field;
class Player;

class MapGenerator {
    bool find_free_position(Field& field, Position& position) const;

public:
    bool build(Field& field, Player& player, int level_index) const;
};

#endif
