#ifndef SAVE_WRITER_H
#define SAVE_WRITER_H

#include <string>
#include <iosfwd>
#include "game_mode.h"

class Game;
class Robot;

class SaveWriter {
    bool write_robot(std::ostream& output, const Robot& robot) const;

public:
    bool save(const std::string& file_name, const Game& game, GameMode mode, int level_index) const;
};

#endif
