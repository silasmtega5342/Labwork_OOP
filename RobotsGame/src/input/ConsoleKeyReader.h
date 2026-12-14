#pragma once

#include "input/IKeyReader.h"

class ConsoleKeyReader : public IKeyReader {
public:
    std::optional<char> readKey() override;
};
