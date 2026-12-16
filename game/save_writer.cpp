#include "save_writer.h"
#include "game.h"
#include "field.h"
#include "cell.h"
#include "robot.h"
#include "player.h"
#include "factory.h"
#include "ability.h"
#include "status.h"
#include <fstream>
#include <cstdio>
#include <vector>
#include <utility>
#include <ostream>

bool SaveWriter::write_robot(std::ostream& output, const Robot& robot) const {
    RobotState state = robot.get_state();
    output << (robot.is_player() ? 'P' : 'B') << '\n';
    output << state.health << ' ' << state.max_health << ' ' << state.attack << ' ' << state.energy << ' ' << state.max_energy << ' ' << state.experience << ' ' << state.experience_to_rank << ' ' << state.rank << ' ' << state.unspent_ranks << ' ' << static_cast<int>(state.faction) << ' ' << state.position.x << ' ' << state.position.y << ' ' << state.speed << ' ' << state.max_speed << '\n';
    output << robot.get_vision_radius() << '\n';

    const std::vector<Ability*>& abilities = robot.get_abilities();
    output << abilities.size() << '\n';
    for (size_t i = 0; i < abilities.size(); i++) {
        if (abilities[i] == nullptr) return false;
        abilities[i]->write_state(output);
        if (!output) return false;
    }

    const std::vector<Status*>& statuses = robot.get_statuses();
    output << statuses.size() << '\n';
    for (size_t i = 0; i < statuses.size(); i++) {
        if (statuses[i] == nullptr) return false;
        statuses[i]->write_state(output);
        if (!output) return false;
    }

    return static_cast<bool>(output);
}

bool SaveWriter::save(const std::string& file_name, const Game& game, GameMode mode, int level_index) const {
    if (file_name.empty() || level_index < 0) return false;

    const Field& field = game.get_field();
    std::string temporary_name = file_name + ".tmp";
    std::ofstream output(temporary_name.c_str(), std::ios::out | std::ios::trunc);
    if (!output.is_open()) return false;

    output << "OOP_GAME_SAVE 1\n";
    output << "SESSION " << static_cast<int>(mode) << ' ' << level_index << ' ' << game.get_turn_number() << ' ' << field.get_height() << ' ' << field.get_width() << '\n';
    output << "CELLS\n";

    for (unsigned int row = 0; row < field.get_height(); row++) {
        for (unsigned int column = 0; column < field.get_width(); column++) {
            const Cell& cell = field.get_cell(Position(row, column));
            output << cell.get_passability() << ' ' << static_cast<int>(cell.is_visible()) << ' ' << static_cast<int>(cell.is_known()) << ' ' << cell.get_status_count();
            for (int i = 0; i < cell.get_status_count(); i++) output << ' ' << cell.get_status_type(i);
            output << '\n';
        }
    }

    const std::vector<Factory*>& factories = field.get_factories();
    output << "FACTORIES " << factories.size() << '\n';
    for (size_t i = 0; i < factories.size(); i++) {
        if (factories[i] == nullptr) {
            output.close();
            std::remove(temporary_name.c_str());
            return false;
        }
        Position position = factories[i]->get_position();
        output << position.x << ' ' << position.y << ' ' << factories[i]->get_period() << ' ' << factories[i]->get_moves_until_create() << '\n';
    }

    const std::vector<std::pair<Position, Robot*>>& robots = field.get_robot_links();
    output << "ROBOTS " << robots.size() << '\n';
    int player_count = 0;
    for (size_t i = 0; i < robots.size(); i++) {
        if (robots[i].second == nullptr) {
            output.close();
            std::remove(temporary_name.c_str());
            return false;
        }
        if (robots[i].second->is_player()) player_count++;
        if (!write_robot(output, *robots[i].second)) {
            output.close();
            std::remove(temporary_name.c_str());
            return false;
        }
    }

    if (player_count != 1 || game.get_player().get_health() == 0) {
        output.close();
        std::remove(temporary_name.c_str());
        return false;
    }

    output << "END\n";
    output.close();
    if (!output) {
        std::remove(temporary_name.c_str());
        return false;
    }

    if (std::rename(temporary_name.c_str(), file_name.c_str()) != 0) {
        std::remove(file_name.c_str());
        if (std::rename(temporary_name.c_str(), file_name.c_str()) != 0) {
            std::remove(temporary_name.c_str());
            return false;
        }
    }

    return true;
}
