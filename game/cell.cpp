#include "cell.h"
#include "robot.h"
#include "slow.h"
#include "burn.h"
#include "shield.h"
#include "overload.h"
#include <cstdlib>

Cell::Cell(int passability_value) {
    set_passability(passability_value);
    visible = false;
    known = false;
}

int Cell::get_passability() const {
    return passability;
}

void Cell::set_passability(int value) {
    if (value < 0)
        passability = 0;
    else if (value > 5)
        passability = 5;
    else
        passability = value;
}

bool Cell::is_passable() const {
    return passability > 0;
}

bool Cell::is_visible() const {
    return visible;
}

void Cell::set_visible(bool value) {
    visible = value;
}

bool Cell::is_known() const {
    return known;
}

void Cell::set_known(bool value) {
    known = value;
}

void Cell::add_status_type(int type) {
    if (status_types.size() < 2) {
        status_types.push_back(type);
    }
}

int Cell::get_status_count() const {
    return status_types.size();
}

void Cell::clear_statuses() {
    status_types.clear();
}

void Cell::apply_status_to(Robot& robot) {
    if (status_types.empty()) return;

    int index = std::rand() % status_types.size();
    int type = status_types[index];

    if (type == 0) robot.add_status(new Slow(1));
    else if (type == 1) robot.add_status(new Burn(5, 2));
    else if (type == 2) robot.add_status(new Shield(15));
    else if (type == 3) robot.add_status(new Overload());

    status_types.erase(status_types.begin() + index);
}

int Cell::get_status_type(int index) const {
    if (index < 0 || index >= static_cast<int>(status_types.size())) {
        return -1;
    }

    return status_types[index];
}
