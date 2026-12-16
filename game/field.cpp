#include "field.h"
#include "robot.h"
#include "factory.h"
#include <cstdlib>

Field::Field(unsigned int height_value, unsigned int width_value) {
    if (height_value < 10)
        height = 10;
    else if (height_value > 50)
        height = 50;
    else
        height = height_value;

    if (width_value < 10)
        width = 10;
    else if (width_value > 50)
        width = 50;
    else
        width = width_value;

    for (unsigned int i = 0; i < height; i++) {
        std::vector<Cell> row;
        for (unsigned int j = 0; j < width; j++) {
            Cell new_cell(1);
            
            int roll = std::rand() % 100;
            if (roll < 10) {
                new_cell.add_status_type(std::rand() % 4); 
            } else if (roll < 15) {
                new_cell.add_status_type(std::rand() % 4);
                new_cell.add_status_type(std::rand() % 4);
            }
            
            row.push_back(new_cell);
        }
        cells.push_back(row);
    }
}

Field::~Field() {
    for (size_t i = 0; i < robot_links.size(); i++) {
        delete robot_links[i].second;
    }
    for (size_t i = 0; i < factories.size(); i++) {
        delete factories[i];
    }
}

unsigned int Field::get_height() const {
    return height;
}

unsigned int Field::get_width() const {
    return width;
}

Cell& Field::get_cell(Position pos) {
    return cells[pos.x][pos.y];
}

const Cell& Field::get_cell(Position pos) const {
    return cells[pos.x][pos.y];
}

bool Field::is_inside(Position pos) const {
    return 0 <= pos.x && pos.x < (int)height && 0 <= pos.y && pos.y < (int)width;
}

bool Field::add_robot(Robot* robot) {
    if (robot == nullptr) return false;

    Position pos = robot->get_position();

    if (!is_inside(pos)) return false;
    if (!cells[pos.x][pos.y].is_passable()) return false;
    if (get_robot_at(pos) != nullptr) return false;

    robot_links.push_back(std::make_pair(pos, robot));
    return true;
}

bool Field::detach_robot(Robot* robot) {
    if (robot == nullptr) return false;

    for (size_t i = 0; i < robot_links.size(); i++) {
        if (robot_links[i].second == robot) {
            robot_links.erase(robot_links.begin() + i);
            return true;
        }
    }

    return false;
}

void Field::remove_robot(Robot* robot) {
    if (robot == nullptr)
        return;

    for (size_t i = 0; i < robot_links.size(); i++) {
        if (robot_links[i].second == robot) {
            robot_links.erase(robot_links.begin() + i);
            break;
        }
    }
    delete robot;
}

void Field::move_robot_link(Robot* robot, Position to) {
    if (robot == nullptr) return;
    for (size_t i = 0; i < robot_links.size(); i++) {
        if (robot_links[i].second == robot) {
            robot_links[i].first = to;
            return;
        }
    }
}

bool Field::add_factory(Factory* factory) {
    if (factory == nullptr) return false;
    Position pos = factory->get_position();

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            Position p(pos.x + i, pos.y + j);

            if (!is_inside(p)) return false;
            if (!cells[p.x][p.y].is_passable() || get_robot_at(p) != nullptr) return false;
            if (get_factory_at(p) != nullptr) return false;
        }
    }

    factories.push_back(factory);
    Position factory_cells[4] = {
        Position(pos.x, pos.y), Position(pos.x, pos.y + 1), Position(pos.x + 1, pos.y), Position(pos.x + 1, pos.y + 1)
    };
    for (int i = 0; i < 4; i++) {
        factory_links.push_back(std::make_pair(factory_cells[i], factory));
        cells[factory_cells[i].x][factory_cells[i].y].set_passability(0);
    }

    return true;
}

Robot* Field::get_robot_at(Position pos) const {
    for (size_t i = 0; i < robot_links.size(); i++) {
        if (robot_links[i].first.is_equal(pos) && robot_links[i].second->get_health() > 0)
            return robot_links[i].second;
    }
    return nullptr;
}

Factory* Field::get_factory_at(Position pos) const {
    for (size_t i = 0; i < factory_links.size(); i++) {
        if (factory_links[i].first.is_equal(pos)) {
            return factory_links[i].second;
        }
    }
    return nullptr;
}

unsigned int Field::count_alive(Faction faction) const {
    unsigned int count = 0;
    for (size_t i = 0; i < robot_links.size(); i++) {
        Robot* robot = robot_links[i].second;
        if (robot->get_health() > 0 && robot->get_faction() == faction) count++;
    }
    return count;
}

const std::vector<std::pair<Position, Robot*>>& Field::get_robot_links() const {
    return robot_links;
}

const std::vector<Factory*>& Field::get_factories() const {
    return factories;
}
