#pragma once

#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "input/Command.h"

class ControlNames {
private:
    std::vector<std::pair<Command, std::string>> commandNames_;

    std::string toLower(const std::string& text) const;

public:
    ControlNames();

    std::vector<Command> allCommands() const;

    std::optional<Command> parseCommand(const std::string& name) const;
    std::string commandName(Command command) const;

    std::optional<char> parseKey(const std::string& token) const;
    std::string keyName(char key) const;
};
