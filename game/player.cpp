#include "player.h"
#include "faction.h"
#include "field.h"
#include "factory.h"
#include "splash_attack.h"
#include <vector>

Player::Player(Position position, unsigned int radius) : Robot(200, 50, 100, 100, Faction::PLAYER, 25, position) {
    if (radius < 1)
        radius = 1;
    vision_radius = radius;
}

unsigned int Player::get_radius() const {
    return vision_radius;
}

void Player::update_visible(Field& field) {
    for (unsigned int i = 0; i < field.get_height(); i++) {
        for (unsigned int j = 0; j < field.get_width(); j++) {
            field.get_cell(Position(i, j)).set_visible(false);
        }
    }

    Position center = get_position();
    int radius = (int)get_radius();
    
    for (int i = -radius; i <= radius; i++) {
        for (int j = -radius; j <= radius; j++) {
            int x = center.x + i;
            int y = center.y + j;
            if (0 <= x && x < (int)field.get_height() && 0 <= y && y < (int)field.get_width()) {
                Cell& cell = field.get_cell(Position(x, y));
                cell.set_visible(true);

                Factory* factory = field.get_factory_at(Position(x, y));
                if (factory != nullptr) {
                    std::vector<Position> occupied = factory->get_occupied_positions();
                    for (size_t k = 0; k < occupied.size(); k++) {
                        field.get_cell(occupied[k]).set_known(true);
                    }
                }
                else if (!cell.is_passable() || cell.get_passability() > 1) {
                    cell.set_known(true);
                }
            }
        }
    }
}

bool Player::is_player() const {
    return true;
}

unsigned int Player::get_vision_radius() const {
    return vision_radius;
}
