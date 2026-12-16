#ifndef GAME_LOOP_H
#define GAME_LOOP_H

#include <memory>
#include "field.h"
#include "player.h"
#include "position.h"
#include "manager.h"
#include "game.h"
#include "level_runner.h"
#include "loaded_game.h"
#include "game_mode.h"
#include "game_loop_result.h"

template <typename LevelSource>
class GameLoop {
    LevelSource levels;
    Manager manager;
    GameMode mode;
    unsigned int field_height;
    unsigned int field_width;

public:
    explicit GameLoop(GameMode mode_value, unsigned int height = 20, unsigned int width = 20) : mode(mode_value), field_height(height), field_width(width) {}

    GameLoopResult run(LevelRunner& runner, LoadedGame* initial_game, LoadedGame& requested_game) {
        std::unique_ptr<Field> current_field;
        std::unique_ptr<Player> player_owner;
        Player* player = nullptr;
        int level_index = 0;
        unsigned int turn_number = 1;
        bool choose_ability = true;

        if (initial_game != nullptr) {
            if (initial_game->get_mode() != mode || initial_game->get_field() == nullptr || initial_game->get_player() == nullptr) return GameLoopResult::Error;
            player = initial_game->get_player();
            current_field = initial_game->take();
            level_index = initial_game->get_level_index();
            turn_number = initial_game->get_turn_number();
            choose_ability = false;
        }
        else {
            player_owner.reset(new Player(Position(1, 1), 4));
            player = player_owner.get();
        }

        while (true) {
            if (!current_field) {
                current_field.reset(new Field(field_height, field_width));
                if (!levels.build(*current_field, *player, level_index)) return GameLoopResult::Error;
                if (player_owner) player_owner.release();
            }

            LevelResult level_result;
            bool next_level = false;
            {
                Game game(*current_field, *player, manager);
                if (!game.restore_turn_number(turn_number)) return GameLoopResult::Error;
                LoadedGame candidate;
                level_result = runner.run(game, choose_ability, mode, level_index, candidate);
                choose_ability = false;

                if (level_result == LevelResult::LoadRequested) {
                    requested_game = std::move(candidate);
                    return GameLoopResult::LoadRequested;
                }

                if (level_result == LevelResult::Completed) {
                    int level_count = levels.get_level_count();
                    if (level_count != 0 && level_index + 1 >= level_count) return GameLoopResult::Completed;
                    player_owner = game.take_player();
                    if (player_owner.get() == nullptr) return GameLoopResult::Error;
                    player = player_owner.get();
                    next_level = true;
                }
            }

            if (level_result == LevelResult::Defeated) return GameLoopResult::Defeated;
            if (level_result == LevelResult::Quit) return GameLoopResult::Quit;
            if (next_level) {
                current_field.reset();
                level_index++;
                turn_number = 1;
            }
        }
    }
};

#endif
