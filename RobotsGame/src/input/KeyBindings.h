#pragma once

#include <map>

#include "input/Command.h"

class KeyBindings {
private:
    std::map<Command, char> keyByCommand_;
    std::map<char, Command> commandByKey_;

public:
    KeyBindings();

    explicit KeyBindings(const std::map<Command, char>& keyByCommand);

    Command commandFor(char key) const;

    char keyFor(Command command) const;
};
