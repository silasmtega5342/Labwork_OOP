#include "rendering/ThemeLoader.h"

#include <cctype>
#include <fstream>
#include <optional>
#include <sstream>
#include <stdexcept>

ThemeLoader::ThemeLoader()
    : entities_{{"player", Entity::Player},
                {"enemy", Entity::Enemy},
                {"factory", Entity::Factory},
                {"wall", Entity::Wall},
                {"slow", Entity::SlowCell},
                {"status", Entity::StatusCell},
                {"floor", Entity::Floor},
                {"cursor", Entity::Cursor}},
      colors_{{"none", Color::None},
              {"black", Color::Black},
              {"red", Color::Red},
              {"green", Color::Green},
              {"yellow", Color::Yellow},
              {"blue", Color::Blue},
              {"magenta", Color::Magenta},
              {"cyan", Color::Cyan},
              {"white", Color::White},
              {"bright_black", Color::BrightBlack},
              {"bright_red", Color::BrightRed},
              {"bright_green", Color::BrightGreen},
              {"bright_yellow", Color::BrightYellow},
              {"bright_blue", Color::BrightBlue},
              {"bright_magenta", Color::BrightMagenta},
              {"bright_cyan", Color::BrightCyan},
              {"bright_white", Color::BrightWhite}},
      modes_{{"playing", LevelSession::Mode::Playing},
             {"ability", LevelSession::Mode::ChoosingAbility},
             {"target", LevelSession::Mode::ChoosingTarget},
             {"rankup", LevelSession::Mode::ChoosingRankUp}} {
}

std::string ThemeLoader::trim(const std::string& text) const {
    const std::string whitespace = " \t\r\n";
    const std::size_t first = text.find_first_not_of(whitespace);
    if (first == std::string::npos) return "";
    const std::size_t last = text.find_last_not_of(whitespace);
    return text.substr(first, last - first + 1);
}

std::string ThemeLoader::toLower(const std::string& text) const {
    std::string result = text;
    for (char& symbol : result) {
        symbol = static_cast<char>(
            std::tolower(static_cast<unsigned char>(symbol)));
    }
    return result;
}

DisplayTheme ThemeLoader::parse(std::istream& input) const {
    DisplayTheme theme;
    std::optional<LevelSession::Mode> section;
    std::string line;
    int lineNumber = 0;

    while (std::getline(input, line)) {
        ++lineNumber;
        const std::string where = "line " + std::to_string(lineNumber) + ": ";

        line = trim(line);
        if (line.empty() || line[0] == '#') continue;

        if (line[0] == '[') {
            if (line.back() != ']') {
                throw std::invalid_argument(where + "a section must look like [name]");
            }
            const std::string name = toLower(trim(line.substr(1, line.size() - 2)));
            if (name == "default") {
                section.reset();
            } else {
                auto mode = modes_.find(name);
                if (mode == modes_.end()) {
                    throw std::invalid_argument(where + "unknown section '" + name + "'");
                }
                section = mode->second;
            }
            continue;
        }

        const std::size_t separator = line.find('=');
        if (separator == std::string::npos) {
            throw std::invalid_argument(where + "expected entity = symbol [color]");
        }

        const std::string entityName = toLower(trim(line.substr(0, separator)));
        auto entity = entities_.find(entityName);
        if (entity == entities_.end()) {
            throw std::invalid_argument(where + "unknown entity '" + entityName + "'");
        }

        std::istringstream words(line.substr(separator + 1));
        std::string symbolText;
        std::string colorText;
        std::string extra;
        words >> symbolText >> colorText >> extra;

        if (symbolText.size() != 1 ||
            !std::isgraph(static_cast<unsigned char>(symbolText[0]))) {
            throw std::invalid_argument(
                where + "the symbol must be one visible character");
        }
        if (!extra.empty()) {
            throw std::invalid_argument(where + "too many values");
        }

        Color color = Color::None;
        if (!colorText.empty()) {
            auto found = colors_.find(toLower(colorText));
            if (found == colors_.end()) {
                throw std::invalid_argument(where + "unknown color '" + colorText + "'");
            }
            color = found->second;
        }

        const DisplayTheme::Glyph glyph{symbolText[0], color};
        if (section) {
            theme.setForMode(*section, entity->second, glyph);
        } else {
            theme.setDefault(entity->second, glyph);
        }
    }
    return theme;
}

ThemeLoader::Result ThemeLoader::load(const std::string& path) const {
    std::ifstream file(path);
    if (!file.is_open()) {
        return {DisplayTheme(), "Style file '" + path +
                "' was not found. Standard symbols are used."};
    }

    try {
        return {parse(file), ""};
    } catch (const std::invalid_argument& error) {
        return {DisplayTheme(), "Style file '" + path + "' is invalid: " +
                error.what() + ". Standard symbols are used."};
    }
}
