#include "input.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <cctype>
#include <termios.h>
#include <unistd.h>

Input::Input() {
    set_default_bindings();
}

void Input::set_default_bindings() {
    bindings.clear();

    bindings[CMD_UP] = 'W';
    bindings[CMD_RIGHT] = 'D';
    bindings[CMD_DOWN] = 'S';
    bindings[CMD_LEFT] = 'A';

    bindings[CMD_EXIT] = 'Q';
    bindings[CMD_END_TURN] = 'E';
    bindings[CMD_SWITCH_VIEW] = 'T';
    bindings[CMD_SAVE] = 'K';
    bindings[CMD_LOAD] = 'L';

    bindings[CMD_ABILITY_1] = '1';
    bindings[CMD_ABILITY_2] = '2';
    bindings[CMD_ABILITY_3] = '3';
    bindings[CMD_ABILITY_4] = '4';
}

bool Input::get_command_by_name(const std::string& name, Command& command) const {
    if (name == "move_up") command = CMD_UP;
    else if (name == "move_right") command = CMD_RIGHT;
    else if (name == "move_down") command = CMD_DOWN;
    else if (name == "move_left") command = CMD_LEFT;
    else if (name == "exit") command = CMD_EXIT;
    else if (name == "end_turn") command = CMD_END_TURN;
    else if (name == "switch_view") command = CMD_SWITCH_VIEW;
    else if (name == "save") command = CMD_SAVE;
    else if (name == "load") command = CMD_LOAD;
    else if (name == "ability_1") command = CMD_ABILITY_1;
    else if (name == "ability_2") command = CMD_ABILITY_2;
    else if (name == "ability_3") command = CMD_ABILITY_3;
    else if (name == "ability_4") command = CMD_ABILITY_4;
    else return false;

    return true;
}

bool Input::load_bindings(const std::string& file_name) {
    std::ifstream file(file_name.c_str());

    if (!file.is_open()) {
        set_default_bindings();
        return false;
    }

    std::map<Command, char> new_bindings;
    std::string key_text;
    std::string command_name;

    while (file >> key_text) {
        if (!(file >> command_name) || key_text.size() != 1) {
            set_default_bindings();
            return false;
        }

        char key = static_cast<char>(std::toupper(static_cast<unsigned char>(key_text[0])));

        Command command;

        if (!get_command_by_name(command_name, command)) {
            set_default_bindings();
            return false;
        }

        if (new_bindings.find(command) != new_bindings.end()) {
            set_default_bindings();
            return false;
        }

        for (std::map<Command, char>::const_iterator it = new_bindings.begin(); it != new_bindings.end(); ++it) {
            if (it->second == key) {
                set_default_bindings();
                return false;
            }
        }

        new_bindings[command] = key;
    }

    if (new_bindings.size() != 13) {
        set_default_bindings();
        return false;
    }

    bindings = new_bindings;
    return true;
}

Command Input::read_command() const {
    termios original;
    bool changed = false;

    if (tcgetattr(STDIN_FILENO, &original) == 0) {
        termios command_mode = original;
        command_mode.c_lflag &= ~(ICANON | ECHO | ISIG);
        command_mode.c_cc[VMIN] = 1;
        command_mode.c_cc[VTIME] = 0;
        changed = tcsetattr(STDIN_FILENO, TCSANOW, &command_mode) == 0;
    }

    char key = 0;
    bool read = static_cast<bool>(std::cin >> key);

    if (changed) tcsetattr(STDIN_FILENO, TCSANOW, &original);
    if (!read || key == '\x03' || key == '\x04') return CMD_EXIT;

    key = static_cast<char>(std::toupper(static_cast<unsigned char>(key)));

    for (std::map<Command, char>::const_iterator it = bindings.begin(); it != bindings.end(); ++it) {
        if (it->second == key) return it->first;
    }

    return CMD_NONE;
}

int Input::read_int() const {
    int value;
    std::cin >> value;

    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1;
    }

    return value;
}
