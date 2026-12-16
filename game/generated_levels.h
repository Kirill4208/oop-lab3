#ifndef GENERATED_LEVELS_H
#define GENERATED_LEVELS_H

#include "map_generator.h"

template <int LevelCount>
class GeneratedLevels {
    MapGenerator generator;

public:
    int get_level_count() const {
        return LevelCount;
    }

    bool build(Field& field, Player& player, int level_index) const {
        return generator.build(field, player, level_index);
    }
};

#endif
