#include "map_generator.h"
#include "field.h"
#include "player.h"
#include "bot.h"
#include "factory.h"
#include "faction.h"
#include "cell.h"
#include "robot.h"
#include <cstdlib>

bool MapGenerator::find_free_position(Field& field, Position& position) const {
    int first_row = field.get_height() / 2;
    int first_column = field.get_width() / 2;

    int row_range = field.get_height() - first_row - 1;
    int column_range = field.get_width() - first_column - 1;

    if (row_range <= 0 || column_range <= 0) {
        return false;
    }

    for (int attempt = 0; attempt < 200; attempt++) {
        int row = first_row + std::rand() % row_range;
        int column = first_column + std::rand() % column_range;

        Position candidate(row, column);

        if (field.get_cell(candidate).is_passable() && field.get_robot_at(candidate) == nullptr && field.get_factory_at(candidate) == nullptr) {

            position = candidate;
            return true;
        }
    }

    return false;
}

bool MapGenerator::build(Field& field, Player& player, int level_index) const {
    if (level_index < 0) {
        return false;
    }

    int height = field.get_height();
    int width = field.get_width();

    for (int row = 0; row < height; row++) {
        for (int column = 0; column < width; column++) {
            Cell& cell = field.get_cell(Position(row, column));

            cell.clear_statuses();
            cell.set_passability(1);

            if (row == 0 || column == 0 || row == height - 1 || column == width - 1) {
                cell.set_passability(0);
            }
        }
    }

    int vertical_wall = width / 2;

    for (int row = 2; row < height - 2; row++) {
        if (row != height / 2) {
            field.get_cell(Position(row, vertical_wall))
                .set_passability(0);
        }
    }

    int horizontal_wall = height / 2 + 3;

    if (horizontal_wall < height - 2) {
        for (int column = 3; column < width - 3; column++) {
            if (column != width / 2 + 2) {
                field.get_cell(Position(horizontal_wall, column))
                    .set_passability(0);
            }
        }
    }

    for (int row = 2; row < 5 && row < height - 1; row++) {
        for (int column = width - 7; column < width - 3; column++) {
            if (column > 0 && column < width - 1) {
                field.get_cell(Position(row, column))
                    .set_passability(3);
            }
        }
    }

    Position factory_position(height - 4, width - 4);
    Factory* factory = new Factory(factory_position, 8);
    if (!field.add_factory(factory)) {
        delete factory;
        return false;
    }

    int status_cells_to_add = 10 + level_index * 5;

    if (status_cells_to_add > 100) {
        status_cells_to_add = 100;
    }

    int statuses_added = 0;
    int attempts = 0;

    while (statuses_added < status_cells_to_add && attempts < 2000) {
        attempts++;

        int row = 1 + std::rand() % (height - 2);
        int column = 1 + std::rand() % (width - 2);

        Cell& cell = field.get_cell(Position(row, column));

        if (!cell.is_passable() || cell.get_status_count() > 0 || (row == 1 && (column == 1 || column == 3))) {
            continue;
        }

        cell.add_status_type(std::rand() % 4);
        statuses_added++;
    }

    player.set_position(Position(1, 1));

    if (!field.add_robot(&player)) {
        return false;
    }

    Bot* ally = new Bot(Position(1, 3), Faction::ALLY);

    if (!field.add_robot(ally)) {
        delete ally;
    }

    int enemy_count = 2 + level_index;

    if (enemy_count > 8) {
        enemy_count = 8;
    }

    for (int i = 0; i < enemy_count; i++) {
        Position enemy_position;

        if (!find_free_position(field, enemy_position)) {
            break;
        }

        Bot* enemy = new Bot(enemy_position, Faction::ENEMY);

        for (int rank = 0; rank < level_index; rank++) {
            enemy->change_xp(static_cast<unsigned int>(100 + rank * 50));
        }

        if (!field.add_robot(enemy)) {
            delete enemy;
        }
    }

    return true;
}
