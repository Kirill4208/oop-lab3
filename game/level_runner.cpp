#include "level_runner.h"
#include "game.h"
#include "input.h"
#include "visual.h"
#include "field.h"
#include "player.h"
#include "position.h"
#include "save_manager.h"
#include <string>
#include <utility>

LevelRunner::LevelRunner(Input& input_ref, Visual& visual_ref) : input(input_ref), visual(visual_ref), current_mode(DisplayMode::Standard) {}

LevelResult LevelRunner::run(Game& game, bool choose_ability, GameMode mode, int level_index, LoadedGame& loaded_game) {
    if (choose_ability) choose_start_ability(game);
    game.get_player().update_visible(game.get_field());

    while (true) {
        visual.draw(game.get_field(), game.get_player(), current_mode);
        if (game.is_finished()) {
            if (game.get_player().get_health() == 0) {
                visual.show_message("=== DEFEAT ===");
                return LevelResult::Defeated;
            }
            visual.show_message("=== VICTORY ===");
            return LevelResult::Completed;
        }
        if (game.get_player().get_unspent_ranks() > 0) {
            level_up(game);
            continue;
        }

        Command command = input.read_command();
        if (command == CMD_EXIT) return LevelResult::Quit;
        else if (command == CMD_END_TURN) game.end_turn();
        else if (command == CMD_UP || command == CMD_DOWN || command == CMD_LEFT || command == CMD_RIGHT) game.move_player(command);
        else if (command == CMD_SWITCH_VIEW) {
            if (current_mode == DisplayMode::Standard) current_mode = DisplayMode::HighlightEnemies;
            else if (current_mode == DisplayMode::HighlightEnemies) current_mode = DisplayMode::HighlightWalls;
            else if (current_mode == DisplayMode::HighlightWalls) current_mode = DisplayMode::HighlightStatuses;
            else current_mode = DisplayMode::Standard;
        }
        else if (command == CMD_SAVE) {
            SaveManager save_manager;
            if (save_manager.save("save.txt", game, mode, level_index)) visual.show_message("Game saved successfully.");
            else visual.show_message("Could not save the game.");
        }
        else if (command == CMD_LOAD) {
            SaveManager save_manager;
            LoadedGame candidate;
            if (save_manager.load("save.txt", candidate)) {
                loaded_game = std::move(candidate);
                return LevelResult::LoadRequested;
            }
            visual.show_message("Could not load the game. Current game is unchanged.");
        }
        else if (command >= CMD_ABILITY_1 && command <= CMD_ABILITY_4) use_player_ability(game, command - CMD_ABILITY_1);
    }
}

void LevelRunner::choose_start_ability(Game& game) {
    while (true) {
        visual.show_message("=== CHOOSE STARTING ABILITY ===\n" "1. Splash Attack\n" "2. Ranged Attack\n" "3. Heal\n" "4. Teleport\n\n" "Enter choice: ");
        int choice = input.read_int();
        if (game.add_starting_ability(choice)) return;
        visual.show_message("Invalid ability choice. Please choose 1-4.");
    }
}

void LevelRunner::level_up(Game& game) {
    Player& player = game.get_player();
    std::string message = "=== LEVEL UP! ===\n";
    message += "Health and stats increased.\n\n";
    message += "Choose an action:\n";
    for (int i = 0; i < player.get_ability_count(); i++) message += std::to_string(i + 1) + ". Upgrade " + player.get_ability_name(i) + "\n";
    if (player.get_ability_count() < 4) message += std::to_string(player.get_ability_count() + 1) + ". Learn a new ability\n";
    message += "\nEnter choice: ";
    visual.show_message(message);
    int choice = input.read_int();
    if (!game.apply_level_up_choice(choice)) visual.show_message("Invalid choice. Please try again.");
}

void LevelRunner::use_player_ability(Game& game, int index) {
    Player& player = game.get_player();
    if (index < 0 || index >= player.get_ability_count()) return;
    Position target = player.get_position();
    if (player.ability_needs_target(index)) {
        visual.show_message("Enter target row and col (e.g. 10 5):");
        int x = input.read_int();
        int y = input.read_int();
        target = Position(x, y);
    }
    if (!game.use_player_ability(index, target)) visual.show_message("Ability failed! (No energy, overload, or invalid target)");
}
