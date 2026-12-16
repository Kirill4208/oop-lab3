#include "position.h"

Position::Position(int x, int y) {
    this->x = x;
    this->y = y;
}

bool Position::is_equal(const Position& other) const {
    return x == other.x && y == other.y;
}
