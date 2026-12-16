#ifndef GAME_H
#define GAME_H

#include "command.h"
#include "position.h"
#include <memory>

class Field;
class Player;
class Manager;

class Game {
    Field& field;
    Player& player;
    Manager& manager;
    unsigned int turn_number;

public:
    Game(Field& field_ref, Player& player_ref, Manager& manager_ref);

    Field& get_field();
    const Field& get_field() const;
    Player& get_player();
    const Player& get_player() const;
    std::unique_ptr<Player> take_player();

    void move_player(Command command);
    void end_turn();
    bool is_finished() const;
    unsigned int get_turn_number() const;
    bool restore_turn_number(unsigned int value);

    bool add_starting_ability(int choice);
    bool apply_level_up_choice(int choice);
    bool use_player_ability(int index, Position target);
};

#endif
