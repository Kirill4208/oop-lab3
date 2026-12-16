#ifndef POSITION_H
#define POSITION_H

struct Position {
    int x;
    int y;

    Position(int x = 0, int y = 0);
    bool is_equal(const Position& other) const;
};

#endif
