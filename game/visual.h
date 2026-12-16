#ifndef VISUAL_H
#define VISUAL_H

#include "display_mode.h"
#include <string>

class Field;
class Player;

class Visual {
public:
    void draw(Field& field, Player& player, DisplayMode mode) const;
    void show_message(const std::string& message) const;
};

#endif
