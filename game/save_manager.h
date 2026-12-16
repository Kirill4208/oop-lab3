#ifndef SAVE_MANAGER_H
#define SAVE_MANAGER_H

#include <string>
#include "game_mode.h"
#include "loaded_game.h"
#include "save_writer.h"
#include "save_reader.h"

class Game;

class SaveManager {
    SaveWriter writer;
    SaveReader reader;

public:
    bool save(const std::string& file_name, const Game& game, GameMode mode, int level_index) const;
    bool load(const std::string& file_name, LoadedGame& loaded_game) const;
};

#endif
