#pragma once

#include <string>

#include "logging/LogLevel.h"

class SingleFileOutput {
private:
    std::string path_;

public:
    explicit SingleFileOutput(std::string path = "game.log");

    void write(LogLevel level, const std::string& line);
};
