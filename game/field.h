#ifndef FIELD_H
#define FIELD_H

#include <vector>
#include <utility>
#include "cell.h"
#include "position.h"
#include "faction.h"

class Robot;
class Factory;

class Field {
    unsigned int height;
    unsigned int width;
    std::vector<std::vector<Cell>> cells;
    std::vector<std::pair<Position, Robot*>> robot_links;
    std::vector<Factory*> factories;
    std::vector<std::pair<Position, Factory*>> factory_links;

public:
    Field(unsigned int height_value, unsigned int width_value);
    ~Field();

    unsigned int get_height() const;
    unsigned int get_width() const;
    Cell& get_cell(Position pos);
    const Cell& get_cell(Position pos) const;
    bool is_inside(Position pos) const;

    bool add_robot(Robot* robot);
    bool detach_robot(Robot* robot);
    void remove_robot(Robot* robot);
    void move_robot_link(Robot* robot, Position to);
    bool add_factory(Factory* factory);

    Robot* get_robot_at(Position pos) const;
    Factory* get_factory_at(Position pos) const;

    unsigned int count_alive(Faction faction) const;

    const std::vector<std::pair<Position, Robot*>>& get_robot_links() const;
    const std::vector<Factory*>& get_factories() const;
};

#endif
