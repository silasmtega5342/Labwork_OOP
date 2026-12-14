#pragma once

#include <set>

#include "logging/LogLevel.h"

class LogSettings {
private:
    std::set<LogLevel> enabled_;

public:
    LogSettings();
    explicit LogSettings(std::set<LogLevel> enabled);

    bool isEnabled(LogLevel level) const;
    void setEnabled(LogLevel level, bool enabled);
    void toggle(LogLevel level);
};
