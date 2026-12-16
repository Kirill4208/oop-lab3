#ifndef SAVE_READER_H
#define SAVE_READER_H

#include <iosfwd>
#include <string>
#include "loaded_game.h"

class SaveReader {
    struct CellRecord;
    struct FactoryRecord;
    struct AbilityRecord;
    struct StatusRecord;
    struct RobotRecord;
    struct SaveData;

    bool read_header(std::istream& input, SaveData& data) const;
    bool read_cells(std::istream& input, SaveData& data) const;
    bool read_factories(std::istream& input, SaveData& data) const;
    bool read_robots(std::istream& input, SaveData& data) const;
    bool build_field(const SaveData& data, LoadedGame& loaded_game) const;

public:
    bool load(const std::string& file_name, LoadedGame& loaded_game) const;
};

#endif
