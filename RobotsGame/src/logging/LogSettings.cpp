#include "logging/LogSettings.h"

#include <utility>

LogSettings::LogSettings()
    : enabled_{LogLevel::ProgramInfo, LogLevel::GameInfo,
               LogLevel::ProgramError, LogLevel::GameError} {
}

LogSettings::LogSettings(std::set<LogLevel> enabled)
    : enabled_(std::move(enabled)) {
}

bool LogSettings::isEnabled(LogLevel level) const {
    return enabled_.count(level) > 0;
}

void LogSettings::setEnabled(LogLevel level, bool enabled) {
    if (enabled) {
        enabled_.insert(level);
    } else {
        enabled_.erase(level);
    }
}

void LogSettings::toggle(LogLevel level) {
    setEnabled(level, !isEnabled(level));
}
