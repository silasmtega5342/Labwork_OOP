#pragma once

#include <iosfwd>
#include <map>
#include <string>

#include "input/Command.h"
#include "input/ControlNames.h"
#include "input/KeyBindings.h"

class KeyBindingsLoader {
public:
    struct Result {
        KeyBindings bindings;
        bool usedDefaults;
        std::string message;
    };

private:
    ControlNames names_;

    std::map<Command, char> parse(std::istream& input) const;
    std::string trim(const std::string& text) const;

public:
    Result load(const std::string& path) const;
};
