#pragma once

#include "input/Command.h"
#include "input/IKeyReader.h"
#include "input/KeyBindings.h"

class InputHandler {
private:
    IKeyReader& reader_;
    const KeyBindings& bindings_;

public:
    InputHandler(IKeyReader& reader, const KeyBindings& bindings);

    Command readCommand();
};
