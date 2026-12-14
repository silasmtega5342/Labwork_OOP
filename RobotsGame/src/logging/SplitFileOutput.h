#pragma once

#include <string>

#include "logging/LogLevel.h"
#include "logging/LogLevelNames.h"

class SplitFileOutput {
private:
    std::string infoPath_;
    std::string errorPath_;
    LogLevelNames names_;

public:
    explicit SplitFileOutput(std::string infoPath = "info.log",
                             std::string errorPath = "errors.log");

    void write(LogLevel level, const std::string& line);
};
