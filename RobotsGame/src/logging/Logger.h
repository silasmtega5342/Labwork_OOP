#pragma once

#include <ctime>
#include <string>
#include <utility>

#include "logging/ILogger.h"
#include "logging/LogLevelNames.h"
#include "logging/LogSettings.h"

template <typename Output>
class Logger : public ILogger {
private:
    Output output_;
    LogSettings settings_;
    LogLevelNames names_;

    std::string timestamp() const {
        std::time_t now = std::time(nullptr);
        std::tm* local = std::localtime(&now);
        if (local == nullptr) return "";

        char buffer[32];
        std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local);
        return buffer;
    }

public:
    explicit Logger(Output output = Output()) : output_(std::move(output)) {
    }

    void log(LogLevel level, const std::string& message) override {
        if (!settings_.isEnabled(level)) return;

        output_.write(level, timestamp() + " [" + names_.tag(level) + "] " + message);
    }

    const LogSettings& settings() const { return settings_; }
    void setSettings(const LogSettings& settings) { settings_ = settings; }
};
