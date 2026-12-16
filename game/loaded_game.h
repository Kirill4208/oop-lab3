#ifndef LOADED_GAME_H
#define LOADED_GAME_H

#include <memory>
#include "field.h"
#include "game_mode.h"

class Player;

class LoadedGame {
    std::unique_ptr<Field> field;
    GameMode mode;
    int level_index;
    unsigned int turn_number;

public:
    LoadedGame();
    LoadedGame(std::unique_ptr<Field> field_value, GameMode mode_value, int level_index_value, unsigned int turn_number_value);
    LoadedGame(LoadedGame&& other) noexcept = default;
    LoadedGame& operator=(LoadedGame&& other) noexcept = default;
    LoadedGame(const LoadedGame& other) = delete;
    LoadedGame& operator=(const LoadedGame& other) = delete;

    Field* get_field();
    const Field* get_field() const;
    Player* get_player();
    const Player* get_player() const;
    GameMode get_mode() const;
    int get_level_index() const;
    unsigned int get_turn_number() const;
    std::unique_ptr<Field> take();
};

#endif
