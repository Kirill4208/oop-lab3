#include "visual.h"
#include "field.h"
#include "player.h"
#include "robot.h"
#include "factory.h"
#include "faction.h"
#include "display_mode.h"
#include <iostream>

#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define RESET   "\033[0m"
#define SQUARE '*'

void Visual::draw(Field& field, Player& player, DisplayMode mode) const {
    for (int i = 0; i < 30; i++) {
        std::cout << '\n';
    }

    for (unsigned int j = 0; j < field.get_width(); j++)
        std::cout << "+--";
    std::cout << "+\n";

    for (unsigned int i = 0; i < field.get_height(); i++) {
        std::cout << "|";
        for (unsigned int j = 0; j < field.get_width(); j++) {
            Position pos((int)i, (int)j);
            Cell& cell = field.get_cell(pos);
            Robot* robot = field.get_robot_at(pos);
            bool is_visible_now = cell.is_visible();
            bool is_known_now = cell.is_known();

            if (mode == DisplayMode::HighlightEnemies && robot != nullptr && is_visible_now && robot->get_faction() == Faction::ENEMY)
                std::cout << "\033[41m\033[37m" << SQUARE << RESET << " ";
            else if (mode == DisplayMode::HighlightWalls && (is_visible_now || is_known_now) && !cell.is_passable())
                std::cout << "\033[47m\033[30m##\033[0m";
            else if (mode == DisplayMode::HighlightStatuses && (is_visible_now || is_known_now) && cell.get_status_count() > 0)
                std::cout << "\033[45m\033[30m!!\033[0m";
            else if (!is_visible_now && !is_known_now)
                std::cout << "//";
            else {
                Factory* factory = field.get_factory_at(pos);

                if (robot != nullptr && is_visible_now) {
                    if (robot->get_faction() == Faction::ENEMY)
                        std::cout << RED << SQUARE << RESET << " ";
                    else if (robot->get_faction() == Faction::ALLY)
                        std::cout << GREEN << SQUARE << RESET << " ";
                    else
                        std::cout << BLUE << SQUARE << RESET << " ";
                } 
                else if (factory != nullptr) {
                    std::cout << YELLOW << SQUARE << RESET << " ";
                } 
                else if (!cell.is_passable()) {
                    std::cout << "##";
                } 
                else if (cell.get_passability() > 1) {
                    std::cout << cell.get_passability() << " ";
                } 
                else {
                    std::cout << "  "; 
                }
            }
            std::cout << "|";
        }
        std::cout << "\n";

        for (unsigned int j = 0; j < field.get_width(); j++)
            std::cout << "+--";
        std::cout << "+\n";
    }

    std::cout << "\n=== PLAYER ===\n";
    std::cout << "Health: " << player.get_health() << "\n";
    std::cout << "Attack: " << player.get_attack() << "\n";
    std::cout << "Energy: " << player.get_energy() << "\n";
    std::cout << "Speed: " << player.get_speed() << "\n";
    std::cout << "Position: " << player.get_position().x << ", " << player.get_position().y << "\n";
    std::cout << "Statuses: ";
    if (player.get_status_count() == 0) {
        std::cout << "None";
    } else {
        for (int i = 0; i < player.get_status_count(); i++) {
            std::cout << player.get_status_name(i);
            if (i < player.get_status_count() - 1) {
                std::cout << ", ";
            }
        }
    }
    std::cout << "\n";
    std::cout << "Abilities: ";
    if (player.get_ability_count() == 0) {
        std::cout << "None";
    } else {
        for (int i = 0; i < player.get_ability_count(); i++) {
            std::cout << player.get_ability_name(i);
            if (i < player.get_ability_count() - 1) {
                std::cout << ", ";
            }
        }
    }
    std::cout << "\n";
    std::cout << "Mode: ";
    if (mode == DisplayMode::Standard) std::cout << "Standard";
    else if (mode == DisplayMode::HighlightEnemies) std::cout << "Enemies Highlighted";
    else if (mode == DisplayMode::HighlightWalls) std::cout << "Walls Highlighted";
    else if (mode == DisplayMode::HighlightStatuses) std::cout << "Statuses Highlighted";
    std::cout << "\n";
    std::cout << "\nControls are loaded from controls.txt.\n";
    std::cout << "Press the assigned key to issue a command.\n";
    std::cout << "Menu choices and target coordinates require Enter.\n";
    if (player.get_ability_count() > 0) {
        std::cout << "Press 1-" << player.get_ability_count() << " to use abilities\n";
    }
}

void Visual::show_message(const std::string& message) const {
    std::cout << "\n" << message << "\n";
}
