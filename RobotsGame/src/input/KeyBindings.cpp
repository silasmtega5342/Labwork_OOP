#include "input/KeyBindings.h"

#include <stdexcept>
#include <string>

#include "input/ControlNames.h"

KeyBindings::KeyBindings()
    : KeyBindings(std::map<Command, char>{
          {Command::Up, 'w'},
          {Command::Down, 's'},
          {Command::Left, 'a'},
          {Command::Right, 'd'},
          {Command::Wait, '.'},
          {Command::UseAbility, 'e'},
          {Command::Confirm, '\n'},
          {Command::Cancel, 'x'},
          {Command::Save, 'p'},
          {Command::Load, 'l'},
          {Command::Quit, 'q'}}) {
}

KeyBindings::KeyBindings(const std::map<Command, char>& keyByCommand) {
    const ControlNames names;
    const std::vector<Command> required = names.allCommands();

    for (Command command : required) {
        if (keyByCommand.find(command) == keyByCommand.end()) {
            throw std::invalid_argument(
                "no key is assigned to command " + names.commandName(command));
        }
    }
    if (keyByCommand.size() != required.size()) {
        throw std::invalid_argument("unknown command in controls");
    }

    for (const auto& entry : keyByCommand) {
        auto inserted = commandByKey_.emplace(entry.second, entry.first);
        if (!inserted.second) {
            throw std::invalid_argument(
                "key " + names.keyName(entry.second) + " is assigned to both " +
                names.commandName(inserted.first->second) + " and " +
                names.commandName(entry.first));
        }
    }
    keyByCommand_ = keyByCommand;
}

Command KeyBindings::commandFor(char key) const {
    auto found = commandByKey_.find(key);
    if (found == commandByKey_.end()) return Command::None;
    return found->second;
}

char KeyBindings::keyFor(Command command) const {
    auto found = keyByCommand_.find(command);
    if (found == keyByCommand_.end()) return '\0';
    return found->second;
}
