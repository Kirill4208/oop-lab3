#ifndef FILE_LEVELS_H
#define FILE_LEVELS_H

#include <string>
#include <vector>

class Field;
class Player;

class FileLevels {
    std::vector<std::string> file_names;

public:
    FileLevels();

    int get_level_count() const;
    bool build(Field& field, Player& player, int level_index) const;
};

#endif
