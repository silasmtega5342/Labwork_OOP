#pragma once

#include <optional>
#include <string>
#include <vector>

#include "logging/LogLevel.h"

class LogLevelNames {
public:
    std::vector<LogLevel> allLevels() const;

    std::string key(LogLevel level) const;
    std::optional<LogLevel> parse(const std::string& key) const;

    std::string tag(LogLevel level) const;
    std::string title(LogLevel level) const;

    bool isError(LogLevel level) const;
};
