#include "logging/LogLevelNames.h"

std::vector<LogLevel> LogLevelNames::allLevels() const {
    return {LogLevel::ProgramInfo, LogLevel::GameInfo,
            LogLevel::ProgramError, LogLevel::GameError};
}

std::string LogLevelNames::key(LogLevel level) const {
    switch (level) {
        case LogLevel::ProgramInfo:  return "ProgramInfo";
        case LogLevel::GameInfo:     return "GameInfo";
        case LogLevel::ProgramError: return "ProgramError";
        case LogLevel::GameError:    return "GameError";
    }
    return "";
}

std::optional<LogLevel> LogLevelNames::parse(const std::string& key) const {
    for (LogLevel level : allLevels()) {
        if (this->key(level) == key) return level;
    }
    return std::nullopt;
}

std::string LogLevelNames::tag(LogLevel level) const {
    switch (level) {
        case LogLevel::ProgramInfo:  return "PROGRAM";
        case LogLevel::GameInfo:     return "GAME";
        case LogLevel::ProgramError: return "PROGRAM ERROR";
        case LogLevel::GameError:    return "GAME ERROR";
    }
    return "";
}

std::string LogLevelNames::title(LogLevel level) const {
    switch (level) {
        case LogLevel::ProgramInfo:  return "Program information";
        case LogLevel::GameInfo:     return "Game information";
        case LogLevel::ProgramError: return "Program errors";
        case LogLevel::GameError:    return "Game errors";
    }
    return "";
}

bool LogLevelNames::isError(LogLevel level) const {
    return level == LogLevel::ProgramError || level == LogLevel::GameError;
}
