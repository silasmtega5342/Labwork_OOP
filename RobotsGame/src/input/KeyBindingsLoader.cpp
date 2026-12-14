#include "input/KeyBindingsLoader.h"

#include <fstream>
#include <stdexcept>

KeyBindingsLoader::Result KeyBindingsLoader::load(const std::string& path) const {
    std::ifstream file(path);
    if (!file.is_open()) {
        return {KeyBindings(), true,
                "Controls file '" + path + "' was not found. "
                "Default controls are used."};
    }

    try {
        std::map<Command, char> parsed = parse(file);
        return {KeyBindings(parsed), false, ""};
    } catch (const std::invalid_argument& error) {
        return {KeyBindings(), true,
                "Controls file '" + path + "' is invalid: " + error.what() +
                ". Default controls are used."};
    }
}

std::map<Command, char> KeyBindingsLoader::parse(std::istream& input) const {
    std::map<Command, char> keyByCommand;
    std::string line;
    int lineNumber = 0;

    while (std::getline(input, line)) {
        ++lineNumber;
        const std::string where = "line " + std::to_string(lineNumber) + ": ";

        line = trim(line);
        if (line.empty() || line[0] == '#') continue;

        const std::size_t separator = line.find('=');
        if (separator == std::string::npos) {
            throw std::invalid_argument(where + "expected Command=Key");
        }

        const std::string commandText = trim(line.substr(0, separator));
        const std::string keyText = trim(line.substr(separator + 1));

        std::optional<Command> command = names_.parseCommand(commandText);
        if (!command) {
            throw std::invalid_argument(
                where + "unknown command '" + commandText + "'");
        }

        std::optional<char> key = names_.parseKey(keyText);
        if (!key) {
            throw std::invalid_argument(where + "unknown key '" + keyText + "'");
        }

        auto existing = keyByCommand.find(*command);
        if (existing != keyByCommand.end() && existing->second != *key) {
            throw std::invalid_argument(
                where + "command " + names_.commandName(*command) +
                " has several different keys");
        }
        keyByCommand[*command] = *key;
    }
    return keyByCommand;
}

std::string KeyBindingsLoader::trim(const std::string& text) const {
    const std::string whitespace = " \t\r\n";
    const std::size_t first = text.find_first_not_of(whitespace);
    if (first == std::string::npos) return "";
    const std::size_t last = text.find_last_not_of(whitespace);
    return text.substr(first, last - first + 1);
}
