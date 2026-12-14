#include "logging/LogSettingsStorage.h"

#include <cctype>
#include <fstream>
#include <map>
#include <stdexcept>

std::string LogSettingsStorage::trim(const std::string& text) const {
    const std::string whitespace = " \t\r\n";
    const std::size_t first = text.find_first_not_of(whitespace);
    if (first == std::string::npos) return "";
    const std::size_t last = text.find_last_not_of(whitespace);
    return text.substr(first, last - first + 1);
}

std::string LogSettingsStorage::toLower(const std::string& text) const {
    std::string result = text;
    for (char& symbol : result) {
        symbol = static_cast<char>(
            std::tolower(static_cast<unsigned char>(symbol)));
    }
    return result;
}

LogSettingsStorage::Result LogSettingsStorage::load(const std::string& path) const {
    std::ifstream file(path);
    if (!file.is_open()) {
        return {LogSettings(), ""};
    }

    std::map<LogLevel, bool> values;
    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        ++lineNumber;
        const std::string where = "line " + std::to_string(lineNumber) + ": ";

        line = trim(line);
        if (line.empty() || line[0] == '#') continue;

        const std::size_t separator = line.find('=');
        if (separator == std::string::npos) {
            return {LogSettings(), "Logging settings file '" + path +
                    "' is invalid: " + where + "expected Level=on/off. "
                    "All log levels are enabled."};
        }

        const std::string key = trim(line.substr(0, separator));
        const std::string value = toLower(trim(line.substr(separator + 1)));

        std::optional<LogLevel> level = names_.parse(key);
        if (!level) {
            return {LogSettings(), "Logging settings file '" + path +
                    "' is invalid: " + where + "unknown log level '" + key +
                    "'. All log levels are enabled."};
        }

        if (value == "on" || value == "yes" || value == "true" || value == "1") {
            values[*level] = true;
        } else if (value == "off" || value == "no" || value == "false" ||
                   value == "0") {
            values[*level] = false;
        } else {
            return {LogSettings(), "Logging settings file '" + path +
                    "' is invalid: " + where + "expected on or off. "
                    "All log levels are enabled."};
        }
    }

    LogSettings settings;
    for (const auto& entry : values) {
        settings.setEnabled(entry.first, entry.second);
    }
    return {settings, ""};
}

void LogSettingsStorage::save(const LogSettings& settings,
                              const std::string& path) const {
    std::ofstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("cannot write logging settings to '" + path + "'");
    }

    for (LogLevel level : names_.allLevels()) {
        file << names_.key(level) << '=' << (settings.isEnabled(level) ? "on" : "off")
             << '\n';
    }
    if (!file) {
        throw std::runtime_error("cannot write logging settings to '" + path + "'");
    }
}
