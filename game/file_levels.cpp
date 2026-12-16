#include "file_levels.h"
#include "field.h"
#include "player.h"
#include "bot.h"
#include "factory.h"
#include "faction.h"
#include "robot.h"
#include <fstream>
#include <vector>

FileLevels::FileLevels() {
    file_names.push_back("levels/level1.txt");
    file_names.push_back("levels/level2.txt");
}

int FileLevels::get_level_count() const {
    return static_cast<int>(file_names.size());
}

bool FileLevels::build(Field& field, Player& player, int level_index) const {
    if (level_index < 0 || level_index >= get_level_count()) {
        return false;
    }

    std::ifstream input(file_names[level_index].c_str());

    if (!input.is_open()) {
        return false;
    }

    std::vector<std::string> rows;
    std::string line;

    while (std::getline(input, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }

        if (!line.empty()) {
            rows.push_back(line);
        }
    }

    if (rows.size() != field.get_height()) {
        return false;
    }

    Position player_start(-1, -1);
    Position factory_start(-1, -1);

    std::vector<Position> enemies;
    std::vector<Position> allies;

    int player_count = 0;
    int factory_count = 0;

    for (unsigned int row = 0; row < field.get_height(); row++) {
        if (rows[row].size() != field.get_width()) {
            return false;
        }

        for (unsigned int column = 0; column < field.get_width(); column++) {
            char symbol = rows[row][column];
            Position position(row, column);

            if (symbol == 'P') {
                player_start = position;
                player_count++;
            }
            else if (symbol == 'E') {
                enemies.push_back(position);
            }
            else if (symbol == 'A') {
                allies.push_back(position);
            }
            else if (symbol == 'F') {
                factory_start = position;
                factory_count++;
            }
            else if (symbol != '.' && symbol != '#' && (symbol < '2' || symbol > '5')) {
                return false;
            }
        }
    }

    if (player_count != 1 || factory_count != 1) {
        return false;
    }

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            Position position(factory_start.x + i, factory_start.y + j);

            if (!field.is_inside(position)) {
                return false;
            }

            char symbol = rows[position.x][position.y];

            if (symbol == '#' || symbol == 'P' || symbol == 'E' || symbol == 'A' || (symbol == 'F' && (i != 0 || j != 0))) {
                return false;
            }
        }
    }

    for (unsigned int row = 0; row < field.get_height(); row++) {
        for (unsigned int column = 0; column < field.get_width(); column++) {
            char symbol = rows[row][column];
            int passability = 1;

            if (symbol == '#') {
                passability = 0;
            }
            else if (symbol >= '2' && symbol <= '5') {
                passability = symbol - '0';
            }

            Cell& cell = field.get_cell(Position(row, column));

            cell.clear_statuses();
            cell.set_passability(passability);
        }
    }

    Factory* factory = new Factory(factory_start, 8);
    if (!field.add_factory(factory)) {
        delete factory;
        return false;
    }

    player.set_position(player_start);

    if (!field.add_robot(&player)) {
        return false;
    }

    for (size_t i = 0; i < allies.size(); i++) {
        Bot* ally = new Bot(allies[i], Faction::ALLY);

        if (!field.add_robot(ally)) {
            delete ally;
        }
    }

    for (size_t i = 0; i < enemies.size(); i++) {
        Bot* enemy = new Bot(enemies[i], Faction::ENEMY);

        for (int rank = 0; rank < level_index; rank++) {
            enemy->change_xp(static_cast<unsigned int>(100 + rank * 50));
        }

        if (!field.add_robot(enemy)) {
            delete enemy;
        }
    }

    return true;
}
