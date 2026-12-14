#include "input/InputHandler.h"

#include <cctype>
#include <optional>

InputHandler::InputHandler(IKeyReader& reader, const KeyBindings& bindings)
    : reader_(reader), bindings_(bindings) {
}

Command InputHandler::readCommand() {
    while (true) {
        std::optional<char> key = reader_.readKey();
        if (!key) return Command::Quit;

        char lowered = static_cast<char>(
            std::tolower(static_cast<unsigned char>(*key)));

        Command command = bindings_.commandFor(lowered);
        if (command != Command::None) return command;
    }
}
