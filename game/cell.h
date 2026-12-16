#ifndef CELL_H
#define CELL_H

#include <vector>

class Robot;

class Cell {
    int passability;
    bool visible;
    bool known;

    std::vector<int> status_types; 

public:
    Cell(int passability);

    int get_passability() const;
    void set_passability(int value);
    bool is_passable() const;

    bool is_visible() const;
    void set_visible(bool value);

    bool is_known() const;
    void set_known(bool value);

    void add_status_type(int type);
    int get_status_count() const;
    void clear_statuses();
    void apply_status_to(Robot& robot);
    int get_status_type(int index) const;
};

#endif
