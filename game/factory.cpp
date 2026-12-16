#include "factory.h"
#include "field.h"
#include "robot.h"
#include "faction.h"
#include "bot.h"

Factory::Factory(Position position, unsigned int base_period) {
    point_left_up = position;

    if (base_period < 1)
        base_period = 1;

    period = base_period;
    moves_until_create = period;
}

Position Factory::get_position() const {
    return point_left_up;
}

void Factory::reduction_moves(Field& field) {
    if (moves_until_create == 1) {
        moves_until_create = period;
        create_robot(field);
    }
    else {
        moves_until_create--;
    }
}

void Factory::create_robot(Field& field) {
    for (int i = -1; i <= 2; i++) {
        for (int j = -1; j <= 2; j++) {
            Position pos(point_left_up.x + i, point_left_up.y + j);

            if (!field.is_inside(pos)) 
                continue;

            if (field.get_robot_at(pos) != nullptr)
                continue;
            if (!field.get_cell(pos).is_passable())
                continue;

            Robot* new_robot = new Bot(pos, Faction::ENEMY);

            if (field.add_robot(new_robot)) {
                return;
            }

            delete new_robot;
        }
    }
}

std::vector<Position> Factory::get_occupied_positions() const {
    std::vector<Position> positions;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            positions.push_back(Position(point_left_up.x + i, point_left_up.y + j));
        }
    }
    return positions;
}

unsigned int Factory::get_period() const {
    return period;
}

unsigned int Factory::get_moves_until_create() const {
    return moves_until_create;
}

bool Factory::restore_moves_until_create(unsigned int value) {
    if (value == 0 || value > period) {
        return false;
    }

    moves_until_create = value;
    return true;
}
