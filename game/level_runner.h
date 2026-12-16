#ifndef LEVEL_RUNNER_H
#define LEVEL_RUNNER_H

#include "display_mode.h"
#include "game_mode.h"

class Game;
class Input;
class Visual;
struct LoadedGame;

enum class LevelResult {
    Completed,
    Defeated,
    Quit,
    LoadRequested
};

class LevelRunner {
    Input& input;
    Visual& visual;
    DisplayMode current_mode;

    void choose_start_ability(Game& game);
    void level_up(Game& game);
    void use_player_ability(Game& game, int index);

public:
    LevelRunner(Input& input_ref, Visual& visual_ref);

    LevelResult run(Game& game, bool choose_ability, GameMode mode, int level_index, LoadedGame& loaded_game);
};

#endif
