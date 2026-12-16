#include "manager.h"
#include "field.h"
#include "robot.h"
#include "factory.h"
#include "cell.h"
#include "faction.h"
#include <vector>
#include <string>
#include <cstdlib>

bool Manager::move_robot(Robot* robot, Position target, Field& field) {
    if (robot == nullptr) return false;
    if (robot->is_slowed()) return false;

    Position current = robot->get_position();
    if (current.is_equal(target)) return false;
    if (!field.is_inside(target)) return false;

    Robot* other = field.get_robot_at(target);
    if (other != nullptr) {
        robot->interact(*other);
        return true; 
    }

    Cell& cell = field.get_cell(target);
    if (!cell.is_passable()) return false;
    if (robot->get_energy() < 10) return false;
    if ((int)robot->get_speed() < cell.get_passability()) return false;

    robot->change_energy(-10);
    robot->change_speed(-cell.get_passability());
    field.get_cell(target).apply_status_to(*robot);
    robot->set_position(target);
    field.move_robot_link(robot, target); 
    return true;
}

void Manager::move_bot(Robot& robot, Field& field) {
    bool acted = true;
    while (acted && robot.get_health() > 0) {
        Position current = robot.get_position();
        Position target = find_move_for(robot, field);
        acted = move_robot(&robot, target, field);
        if (target.is_equal(current)) break;
    }
}

void Manager::move_all_robots(Field& field) {
    std::vector<Robot*> queue;
    const std::vector<std::pair<Position, Robot*>>& links = field.get_robot_links();

    for (size_t i = 0; i < links.size(); i++) {
        Robot* robot = links[i].second;
        if (robot != nullptr && robot->get_health() > 0 && robot->get_faction() != Faction::PLAYER) {
            queue.push_back(robot);
        }
    }

    for (size_t i = 0; i < queue.size(); i++) {
        size_t j = std::rand() % queue.size();
        Robot* temp = queue[i];
        queue[i] = queue[j];
        queue[j] = temp;
    }

    for (size_t i = 0; i < queue.size(); i++) {
        Robot* robot = queue[i];

        if (robot->get_health() == 0) continue;

        if (robot->get_ability_count() > 0) {
            const char* ability_name = robot->get_ability_name(0);
            if (std::string(ability_name) == "Heal") {
                while (robot->get_health() < robot->get_max_health() / 2) {
                    if (!robot->use_ability(0, field, robot->get_position())) break; 
                }
            }
            else if (std::string(ability_name) == "Teleport") {
                int attempts = 0;
                while (std::rand() % 100 < 20 && attempts < 5) {
                    Position rand_target(robot->get_position().x + (std::rand() % 11 - 5), robot->get_position().y + (std::rand() % 11 - 5));
                    if (!robot->use_ability(0, field, rand_target)) break;
                    attempts++;
                }
            }
        }

        move_bot(*robot, field);

        robot->on_turn_end();
        robot->recover_energy();
        robot->recover_speed();
    }
}

void Manager::move_factories(Field& field) {
    const std::vector<Factory*>& list = field.get_factories();
    for (size_t i = 0; i < list.size(); i++) {
        if (list[i] != nullptr) {
            list[i]->reduction_moves(field);
        }
    }
}

void Manager::remove_dead(Field& field) {
    std::vector<Robot*> snapshot;
    const std::vector<std::pair<Position, Robot*>>& links = field.get_robot_links();

    for (size_t i = 0; i < links.size(); i++) {
        if (links[i].second != nullptr && links[i].second->get_health() == 0) {
            if (links[i].second->get_faction() != Faction::PLAYER) {
                snapshot.push_back(links[i].second);
            }
        }
    }

    for (size_t i = 0; i < snapshot.size(); i++) {
        field.remove_robot(snapshot[i]);
    }
}

Position Manager::find_move_for(Robot& robot, Field& field) {
    Position current = robot.get_position();

    Position neighbors[4] = {
        Position(current.x - 1, current.y), Position(current.x + 1, current.y), Position(current.x, current.y - 1), Position(current.x, current.y + 1)
    };

    std::vector<Position> attack_moves;
    std::vector<Position> walk_moves;

    for (int i = 0; i < 4; i++) {
        Position candidate = neighbors[i];

        if (!field.is_inside(candidate))
            continue;

        Robot* other = field.get_robot_at(candidate);

        if (other != nullptr && other->get_health() > 0) {
            if (robot.get_energy() >= 20) {
                bool this_is_enemy = (robot.get_faction() == Faction::ENEMY);
                bool other_is_enemy = (other->get_faction() == Faction::ENEMY);
                if (this_is_enemy != other_is_enemy) {
                    attack_moves.push_back(candidate);
                }
            }
        }
        else {
            Cell& cell = field.get_cell(candidate);
            if (cell.is_passable() && robot.get_energy() >= 10 && (int)robot.get_speed() >= cell.get_passability()) {
                walk_moves.push_back(candidate);
            }
        }
    }

    if (!attack_moves.empty()) {
        return attack_moves[std::rand() % attack_moves.size()];
    }

    if (!walk_moves.empty()) {
        return walk_moves[std::rand() % walk_moves.size()];
    }

    return current;
}
