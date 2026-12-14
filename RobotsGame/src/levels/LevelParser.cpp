#include "levels/LevelParser.h"

#include <cctype>
#include <sstream>
#include <stdexcept>
#include <utility>

std::string LevelParser::trim(const std::string& text) const {
    const std::string whitespace = " \t\r\n";
    const std::size_t first = text.find_first_not_of(whitespace);
    if (first == std::string::npos) return "";
    const std::size_t last = text.find_last_not_of(whitespace);
    return text.substr(first, last - first + 1);
}

std::string LevelParser::toLower(const std::string& text) const {
    std::string result = text;
    for (char& symbol : result) {
        symbol = static_cast<char>(
            std::tolower(static_cast<unsigned char>(symbol)));
    }
    return result;
}

Level LevelParser::parse(const std::vector<std::string>& lines,
                         int firstLineNumber) const {
    int enemyRank = 1;
    int spawnInterval = 4;
    std::vector<StatusLine> statusLines;
    std::vector<std::string> mapRows;
    int mapFirstLine = 0;

    bool inMap = false;
    bool mapFinished = false;

    for (std::size_t i = 1; i < lines.size(); ++i) {
        const int lineNumber = firstLineNumber + static_cast<int>(i);
        const std::string where = "line " + std::to_string(lineNumber) + ": ";
        const std::string line = trim(lines[i]);

        if (inMap) {
            if (toLower(line) == "end") {
                inMap = false;
                mapFinished = true;
                continue;
            }
            std::string row;
            for (char symbol : line) {
                if (!std::isspace(static_cast<unsigned char>(symbol))) {
                    row += symbol;
                }
            }
            if (!row.empty()) mapRows.push_back(row);
            continue;
        }

        if (line.empty() || line[0] == '#') continue;

        if (mapFinished) {
            throw std::invalid_argument(where + "unexpected text after 'end'");
        }

        std::istringstream words(line);
        std::string key;
        words >> key;
        key = toLower(key);

        if (key == "map") {
            inMap = true;
            mapFirstLine = lineNumber + 1;
        } else if (key == "rank") {
            if (!(words >> enemyRank) || enemyRank < 1) {
                throw std::invalid_argument(where + "rank must be a number >= 1");
            }
        } else if (key == "interval") {
            if (!(words >> spawnInterval) || spawnInterval < 1) {
                throw std::invalid_argument(
                    where + "interval must be a number >= 1");
            }
        } else if (key == "status") {
            StatusLine status{0, 0, "", lineNumber};
            if (!(words >> status.x >> status.y >> status.name)) {
                throw std::invalid_argument(
                    where + "expected: status X Y StatusName");
            }
            if (!statuses_.createByName(status.name)) {
                throw std::invalid_argument(
                    where + "unknown status '" + status.name + "'");
            }
            statusLines.push_back(status);
        } else {
            throw std::invalid_argument(where + "unknown option '" + key + "'");
        }
    }

    if (inMap) {
        throw std::invalid_argument(
            "line " + std::to_string(firstLineNumber + static_cast<int>(lines.size())) +
            ": the map is not closed with 'end'");
    }
    if (!mapFinished) {
        throw std::invalid_argument(
            "line " + std::to_string(firstLineNumber) + ": the level has no map");
    }

    const std::size_t width = mapRows.empty() ? 0 : mapRows[0].size();
    for (std::size_t y = 0; y < mapRows.size(); ++y) {
        if (mapRows[y].size() != width) {
            throw std::invalid_argument(
                "line " + std::to_string(mapFirstLine + static_cast<int>(y)) +
                ": map rows must all have the same length");
        }
    }

    Field field(static_cast<int>(width), static_cast<int>(mapRows.size()));
    std::vector<Position> enemies;
    std::vector<Factory> factories;
    std::vector<Position> starts;

    for (std::size_t y = 0; y < mapRows.size(); ++y) {
        for (std::size_t x = 0; x < width; ++x) {
            const Position p{static_cast<int>(x), static_cast<int>(y)};
            const char symbol = mapRows[y][x];

            switch (symbol) {
                case '.': break;
                case '#': field.setCell(p, Cell::Type::Wall); break;
                case '~': field.setCell(p, Cell::Type::Slow); break;
                case 'P': case 'p': starts.push_back(p); break;
                case 'E': case 'e': enemies.push_back(p); break;
                case 'F': case 'f': factories.push_back(Factory(p, spawnInterval)); break;
                default:
                    throw std::invalid_argument(
                        "line " + std::to_string(mapFirstLine + static_cast<int>(y)) +
                        ": unknown map symbol '" + std::string(1, symbol) + "'");
            }
        }
    }

    if (starts.size() != 1) {
        throw std::invalid_argument(
            "line " + std::to_string(firstLineNumber) +
            ": the map must contain exactly one player start 'P'");
    }

    for (const StatusLine& status : statusLines) {
        const Position p{status.x, status.y};
        const std::string where = "line " + std::to_string(status.lineNumber) + ": ";

        if (!field.isPassable(p)) {
            throw std::invalid_argument(
                where + "status cell (" + std::to_string(status.x) + ", " +
                std::to_string(status.y) + ") is outside the map or a wall");
        }

        Cell& cell = field.cellAt(p);
        const std::size_t before = cell.statusCount();
        cell.addStatus(statuses_.createByName(status.name));
        if (cell.statusCount() == before) {
            throw std::invalid_argument(
                where + "a cell can hold at most two statuses");
        }
    }

    try {
        return Level(std::move(field), std::move(enemies), std::move(factories),
                     starts[0], enemyRank);
    } catch (const std::invalid_argument& error) {
        throw std::invalid_argument(
            "level at line " + std::to_string(firstLineNumber) + ": " +
            error.what());
    }
}
