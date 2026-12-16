#ifndef INPUT_H
#define INPUT_H

#include "command.h"
#include <map>
#include <string>

class Input {
    std::map<Command, char> bindings;

    void set_default_bindings();
    bool get_command_by_name(const std::string& name, Command& command) const;

public:
    Input();

    Command read_command() const;
    int read_int() const;

    bool load_bindings(const std::string& file_name);
};

#endif
