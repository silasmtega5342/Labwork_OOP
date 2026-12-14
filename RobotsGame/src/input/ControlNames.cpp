#include "input/ControlNames.h"

#include <cctype>

ControlNames::ControlNames()
    : commandNames_{
          {Command::Up, "Up"},
          {Command::Down, "Down"},
          {Command::Left, "Left"},
          {Command::Right, "Right"},
          {Command::Wait, "Wait"},
          {Command::UseAbility, "UseAbility"},
          {Command::Confirm, "Confirm"},
          {Command::Cancel, "Cancel"},
          {Command::Save, "Save"},
          {Command::Load, "Load"},
          {Command::Quit, "Quit"}} {
}

std::string ControlNames::toLower(const std::string& text) const {
    std::string result = text;
    for (char& symbol : result) {
        symbol = static_cast<char>(
            std::tolower(static_cast<unsigned char>(symbol)));
    }
    return result;
}

std::vector<Command> ControlNames::allCommands() const {
    std::vector<Command> commands;
    for (const auto& entry : commandNames_) {
        commands.push_back(entry.first);
    }
    return commands;
}

std::optional<Command> ControlNames::parseCommand(const std::string& name) const {
    const std::string wanted = toLower(name);
    for (const auto& entry : commandNames_) {
        if (toLower(entry.second) == wanted) return entry.first;
    }
    return std::nullopt;
}

std::string ControlNames::commandName(Command command) const {
    for (const auto& entry : commandNames_) {
        if (entry.first == command) return entry.second;
    }
    return "None";
}

std::optional<char> ControlNames::parseKey(const std::string& token) const {
    const std::string lower = toLower(token);
    if (lower == "enter") return '\n';
    if (lower == "space") return ' ';

    if (lower.size() == 1 && std::isgraph(static_cast<unsigned char>(lower[0]))) {
        return lower[0];
    }
    return std::nullopt;
}

std::string ControlNames::keyName(char key) const {
    if (key == '\n') return "Enter";
    if (key == ' ') return "Space";
    return std::string(1, static_cast<char>(
        std::toupper(static_cast<unsigned char>(key))));
}
