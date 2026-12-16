#include "loaded_game.h"
#include "player.h"
#include "robot.h"
#include <utility>

LoadedGame::LoadedGame() : mode(GameMode::Fixed), level_index(0), turn_number(1) {}

LoadedGame::LoadedGame(std::unique_ptr<Field> field_value, GameMode mode_value, int level_index_value, unsigned int turn_number_value) : field(std::move(field_value)), mode(mode_value), level_index(level_index_value), turn_number(turn_number_value) {}

Field* LoadedGame::get_field() {
    return field.get();
}

const Field* LoadedGame::get_field() const {
    return field.get();
}

Player* LoadedGame::get_player() {
    if (!field) return nullptr;
    const std::vector<std::pair<Position, Robot*>>& robots = field->get_robot_links();
    for (size_t i = 0; i < robots.size(); i++) {
        if (robots[i].second != nullptr && robots[i].second->is_player()) return static_cast<Player*>(robots[i].second);
    }
    return nullptr;
}

const Player* LoadedGame::get_player() const {
    if (!field) return nullptr;
    const std::vector<std::pair<Position, Robot*>>& robots = field->get_robot_links();
    for (size_t i = 0; i < robots.size(); i++) {
        if (robots[i].second != nullptr && robots[i].second->is_player()) return static_cast<const Player*>(robots[i].second);
    }
    return nullptr;
}

GameMode LoadedGame::get_mode() const {
    return mode;
}

int LoadedGame::get_level_index() const {
    return level_index;
}

unsigned int LoadedGame::get_turn_number() const {
    return turn_number;
}

std::unique_ptr<Field> LoadedGame::take() {
    return std::move(field);
}
