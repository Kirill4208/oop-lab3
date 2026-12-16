#include "menu.h"
#include "input.h"
#include "visual.h"
#include "level_runner.h"
#include "game_loop.h"
#include "file_levels.h"
#include "generated_levels.h"
#include "save_manager.h"
#include "game_loop_result.h"
#include <utility>

Menu::Menu(Input& input_ref, Visual& visual_ref) : input(input_ref), visual(visual_ref) {}

void Menu::run_loaded_game(LevelRunner& runner, LoadedGame loaded_game) {
    while (true) {
        LoadedGame requested_game;
        GameLoopResult result = GameLoopResult::Error;
        if (loaded_game.get_mode() == GameMode::Fixed) {
            GameLoop<FileLevels> game(GameMode::Fixed);
            result = game.run(runner, &loaded_game, requested_game);
        }
        else if (loaded_game.get_mode() == GameMode::Random) {
            GameLoop<GeneratedLevels<3>> game(GameMode::Random);
            result = game.run(runner, &loaded_game, requested_game);
        }
        else if (loaded_game.get_mode() == GameMode::Endless) {
            GameLoop<GeneratedLevels<0>> game(GameMode::Endless);
            result = game.run(runner, &loaded_game, requested_game);
        }

        if (result == GameLoopResult::LoadRequested) {
            loaded_game = std::move(requested_game);
            continue;
        }
        if (result == GameLoopResult::Completed) visual.show_message("=== ALL LEVELS COMPLETED ===");
        else if (result == GameLoopResult::Error) visual.show_message("Could not continue the loaded game.");
        return;
    }
}

void Menu::run_new_fixed_game(LevelRunner& runner) {
    GameLoop<FileLevels> game(GameMode::Fixed);
    LoadedGame requested_game;
    GameLoopResult result = game.run(runner, nullptr, requested_game);
    if (result == GameLoopResult::LoadRequested) run_loaded_game(runner, std::move(requested_game));
    else if (result == GameLoopResult::Completed) visual.show_message("=== ALL LEVELS COMPLETED ===");
    else if (result == GameLoopResult::Error) visual.show_message("Cannot build or load the level.");
}

void Menu::run_new_random_game(LevelRunner& runner) {
    GameLoop<GeneratedLevels<3>> game(GameMode::Random);
    LoadedGame requested_game;
    GameLoopResult result = game.run(runner, nullptr, requested_game);
    if (result == GameLoopResult::LoadRequested) run_loaded_game(runner, std::move(requested_game));
    else if (result == GameLoopResult::Completed) visual.show_message("=== ALL LEVELS COMPLETED ===");
    else if (result == GameLoopResult::Error) visual.show_message("Cannot build or load the level.");
}

void Menu::run_new_endless_game(LevelRunner& runner) {
    GameLoop<GeneratedLevels<0>> game(GameMode::Endless);
    LoadedGame requested_game;
    GameLoopResult result = game.run(runner, nullptr, requested_game);
    if (result == GameLoopResult::LoadRequested) run_loaded_game(runner, std::move(requested_game));
    else if (result == GameLoopResult::Completed) visual.show_message("=== ALL LEVELS COMPLETED ===");
    else if (result == GameLoopResult::Error) visual.show_message("Cannot build or load the level.");
}

void Menu::run() {
    if (!input.load_bindings("controls.txt")) visual.show_message("Controls file is missing or invalid. Default controls are used.");
    LevelRunner runner(input, visual);
    while (true) {
        visual.show_message("========== MAIN MENU ==========\n" "1. Fixed levels\n" "2. Random levels (3)\n" "3. Endless mode\n" "4. Load game\n" "5. Exit\n" "Enter choice: ");
        int choice = input.read_int();
        if (choice == 1) run_new_fixed_game(runner);
        else if (choice == 2) run_new_random_game(runner);
        else if (choice == 3) run_new_endless_game(runner);
        else if (choice == 4) {
            SaveManager save_manager;
            LoadedGame loaded_game;
            if (save_manager.load("save.txt", loaded_game)) run_loaded_game(runner, std::move(loaded_game));
            else visual.show_message("Could not load save.txt.");
        }
        else if (choice == 5) return;
        else visual.show_message("Invalid menu choice.");
    }
}
