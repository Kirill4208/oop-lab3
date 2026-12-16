#include "game.h"
#include "field.h"
#include "player.h"
#include "manager.h"
#include "robot.h"
#include "faction.h"
#include "splash_attack.h"
#include "ranged_attack.h"
#include "heal.h"
#include "teleport.h"

Game::Game(Field& field_ref, Player& player_ref, Manager& manager_ref) : field(field_ref), player(player_ref), manager(manager_ref), turn_number(1) {}

Field& Game::get_field() {
    return field;
}

const Field& Game::get_field() const {
    return field;
}

Player& Game::get_player() {
    return player;
}

const Player& Game::get_player() const {
    return player;
}

std::unique_ptr<Player> Game::take_player() {
    if (!field.detach_robot(&player)) {
        return std::unique_ptr<Player>();
    }

    player.prepare_for_next_level();

    return std::unique_ptr<Player>(&player);
}

void Game::move_player(Command command) {
    Position target = player.get_position();

    if (command == CMD_UP)    target.x -= 1;
    if (command == CMD_RIGHT) target.y += 1;
    if (command == CMD_DOWN)  target.x += 1;
    if (command == CMD_LEFT)  target.y -= 1;

    manager.move_robot(&player, target, field);
    manager.remove_dead(field);
    player.update_visible(field);
}

void Game::end_turn() {
    manager.move_factories(field);
    manager.move_all_robots(field);
    manager.remove_dead(field);

    player.on_turn_end();
    player.recover_energy();
    player.recover_speed();
    turn_number++;
}

bool Game::is_finished() const {
    if (player.get_health() == 0) return true;
    if (field.count_alive(Faction::ENEMY) == 0) return true;

    return false;
}

unsigned int Game::get_turn_number() const {
    return turn_number;
}

bool Game::restore_turn_number(unsigned int value) {
    if (value == 0) {
        return false;
    }

    turn_number = value;
    return true;
}

bool Game::add_starting_ability(int choice) {
    if (choice == 1) {
        player.add_ability(new SplashAttack(15, 10));
    }
    else if (choice == 2) {
        player.add_ability(new RangedAttack(20, 15));
    }
    else if (choice == 3) {
        player.add_ability(new Heal(20, 10));
    }
    else if (choice == 4) {
        player.add_ability(new Teleport(10));
    }
    else {
        return false;
    }

    return true;
}

bool Game::apply_level_up_choice(int choice) {
    bool valid_choice = false;

    if (choice >= 1 && choice <= player.get_ability_count()) {
        player.upgrade_ability(choice - 1);
        valid_choice = true;
    }
    else if (player.get_ability_count() < 4 && choice == player.get_ability_count() + 1) {
        player.add_random_ability();
        valid_choice = true;
    }

    if (valid_choice) {
        player.spend_rank();
    }

    return valid_choice;
}

bool Game::use_player_ability(int index, Position target) {
    if (index < 0 || index >= player.get_ability_count()) {
        return false;
    }

    bool used = player.use_ability(index, field, target);

    manager.remove_dead(field);
    player.update_visible(field);

    return used;
}
