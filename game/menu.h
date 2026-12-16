#ifndef MENU_H
#define MENU_H

class Input;
class Visual;
class LevelRunner;
struct LoadedGame;

class Menu {
    Input& input;
    Visual& visual;

    void run_loaded_game(LevelRunner& runner, LoadedGame loaded_game);
    void run_new_fixed_game(LevelRunner& runner);
    void run_new_random_game(LevelRunner& runner);
    void run_new_endless_game(LevelRunner& runner);

public:
    Menu(Input& input_ref, Visual& visual_ref);

    void run();
};

#endif
