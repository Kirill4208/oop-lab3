#ifndef PLAYER_H
#define PLAYER_H

#include "robot.h"

class Field;

class Player : public Robot {
    unsigned int vision_radius;

public:
    Player(Position position, unsigned int radius);
    unsigned int get_radius() const;
    bool is_player() const override;
    unsigned int get_vision_radius() const override;
    void update_visible(Field& field);
};

#endif
