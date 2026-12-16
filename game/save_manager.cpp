#include "save_manager.h"

bool SaveManager::save(const std::string& file_name, const Game& game, GameMode mode, int level_index) const {
    return writer.save(file_name, game, mode, level_index);
}

bool SaveManager::load(const std::string& file_name, LoadedGame& loaded_game) const {
    return reader.load(file_name, loaded_game);
}
