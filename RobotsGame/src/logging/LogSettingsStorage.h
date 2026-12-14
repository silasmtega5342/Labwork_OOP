#pragma once

#include <string>

#include "logging/LogLevelNames.h"
#include "logging/LogSettings.h"

class LogSettingsStorage {
public:
    struct Result {
        LogSettings settings;
        std::string message;
    };

private:
    LogLevelNames names_;

    std::string trim(const std::string& text) const;
    std::string toLower(const std::string& text) const;

public:
    Result load(const std::string& path) const;

    void save(const LogSettings& settings, const std::string& path) const;
};
