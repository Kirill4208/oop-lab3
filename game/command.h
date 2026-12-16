#ifndef COMMAND_H
#define COMMAND_H

enum Command {
    CMD_EXIT = -1,
    CMD_END_TURN = 0,
    CMD_UP = 1,
    CMD_RIGHT = 2,
    CMD_DOWN = 3,
    CMD_LEFT = 4,
    CMD_NONE = 5,
    CMD_ABILITY_1 = 6,
    CMD_ABILITY_2 = 7,
    CMD_ABILITY_3 = 8,
    CMD_ABILITY_4 = 9,
    CMD_SWITCH_VIEW = 10,
    CMD_SAVE = 11,
    CMD_LOAD = 12
};

#endif
