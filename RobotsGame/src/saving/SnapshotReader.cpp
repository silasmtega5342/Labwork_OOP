#include "saving/SnapshotReader.h"

#include <cctype>
#include <istream>
#include <sstream>
#include <stdexcept>

namespace {
const char* const kWhitespace = " \t\r\n";
}

std::string SnapshotReader::decode(const std::string& text) const {
    std::string result = text;
    for (char& symbol : result) {
        if (symbol == '_') symbol = ' ';
    }
    return result;
}

std::vector<std::string> SnapshotReader::nextRecord(std::istream& in, int& line,
                                                    const std::string& keyword) const {
    std::string text;
    while (std::getline(in, text)) {
        ++line;

        const std::size_t first = text.find_first_not_of(kWhitespace);
        if (first == std::string::npos || text[first] == '#') continue;

        std::istringstream words(text);
        std::vector<std::string> tokens;
        std::string token;
        while (words >> token) tokens.push_back(token);

        if (tokens[0] != keyword) {
            throw std::invalid_argument(
                "line " + std::to_string(line) + ": expected '" + keyword +
                "' but found '" + tokens[0] + "'");
        }
        return tokens;
    }

    throw std::invalid_argument("unexpected end of file: expected '" + keyword + "'");
}

long long SnapshotReader::toNumber(const std::string& token, int line,
                                   const std::string& what) const {
    const std::string where = "line " + std::to_string(line) + ": ";
    try {
        std::size_t used = 0;
        const long long value = std::stoll(token, &used);
        if (used != token.size()) {
            throw std::invalid_argument("");
        }
        return value;
    } catch (const std::exception&) {
        throw std::invalid_argument(where + what + " must be a whole number, found '" +
                                    token + "'");
    }
}

int SnapshotReader::toInt(const std::string& token, int line,
                          const std::string& what) const {
    const long long value = toNumber(token, line, what);
    if (value < -1000000000LL || value > 1000000000LL) {
        throw std::invalid_argument("line " + std::to_string(line) + ": " + what +
                                    " is out of range");
    }
    return static_cast<int>(value);
}

bool SnapshotReader::toFlag(const std::string& token, int line,
                            const std::string& what) const {
    const long long value = toNumber(token, line, what);
    if (value != 0 && value != 1) {
        throw std::invalid_argument("line " + std::to_string(line) + ": " + what +
                                    " must be 0 or 1");
    }
    return value == 1;
}

std::size_t SnapshotReader::toCount(const std::string& token, int line,
                                    const std::string& what) const {
    const long long value = toNumber(token, line, what);
    if (value < 0 || value > kMaxCount) {
        throw std::invalid_argument("line " + std::to_string(line) + ": " + what +
                                    " is out of range");
    }
    return static_cast<std::size_t>(value);
}

void SnapshotReader::requireTokens(const std::vector<std::string>& tokens,
                                   std::size_t count, int line) const {
    if (tokens.size() != count) {
        throw std::invalid_argument(
            "line " + std::to_string(line) + ": '" + tokens[0] + "' expects " +
            std::to_string(count - 1) + " values but has " +
            std::to_string(tokens.size() - 1));
    }
}

GameSnapshot::StatusData SnapshotReader::readStatus(
        const std::vector<std::string>& tokens, std::size_t& index, int line) const {
    if (index + 2 > tokens.size()) {
        throw std::invalid_argument("line " + std::to_string(line) +
                                    ": a status is incomplete");
    }

    GameSnapshot::StatusData status;
    status.name = decode(tokens[index++]);
    const std::size_t count = toCount(tokens[index++], line, "status parameter count");

    if (index + count > tokens.size()) {
        throw std::invalid_argument("line " + std::to_string(line) +
                                    ": a status has too few parameters");
    }
    for (std::size_t i = 0; i < count; ++i) {
        status.parameters.push_back(toInt(tokens[index++], line, "status parameter"));
    }
    return status;
}

GameSnapshot::CellData SnapshotReader::readCell(std::istream& in, int& line) const {
    std::vector<std::string> tokens = nextRecord(in, line, "cell");
    if (tokens.size() < 3) {
        throw std::invalid_argument("line " + std::to_string(line) +
                                    ": 'cell' needs a type and a status count");
    }

    GameSnapshot::CellData cell;
    std::optional<Cell::Type> type = names_.parseCellType(tokens[1]);
    if (!type) {
        throw std::invalid_argument("line " + std::to_string(line) +
                                    ": unknown cell type '" + tokens[1] + "'");
    }
    cell.type = *type;

    const std::size_t count = toCount(tokens[2], line, "cell status count");
    std::size_t index = 3;
    for (std::size_t i = 0; i < count; ++i) {
        cell.statuses.push_back(readStatus(tokens, index, line));
    }
    if (index != tokens.size()) {
        throw std::invalid_argument("line " + std::to_string(line) +
                                    ": unexpected values at the end of the cell");
    }
    return cell;
}

GameSnapshot::RobotData SnapshotReader::readRobot(std::istream& in, int& line) const {
    std::vector<std::string> tokens = nextRecord(in, line, "robot");
    requireTokens(tokens, 14, line);

    GameSnapshot::RobotData robot;
    std::optional<Robot::Faction> faction = names_.parseFaction(tokens[1]);
    if (!faction) {
        throw std::invalid_argument("line " + std::to_string(line) +
                                    ": unknown faction '" + tokens[1] + "'");
    }
    robot.faction = *faction;
    robot.health = toInt(tokens[2], line, "health");
    robot.maxHealth = toInt(tokens[3], line, "maximum health");
    robot.attack = toInt(tokens[4], line, "attack");
    robot.energy = toInt(tokens[5], line, "energy");
    robot.maxEnergy = toInt(tokens[6], line, "maximum energy");
    robot.speed = toInt(tokens[7], line, "speed");
    robot.experience = toInt(tokens[8], line, "experience");
    robot.experienceToRankUp = toInt(tokens[9], line, "experience to rank up");
    robot.rank = toInt(tokens[10], line, "rank");
    robot.x = toInt(tokens[11], line, "x");
    robot.y = toInt(tokens[12], line, "y");
    robot.pendingRankUp = toFlag(tokens[13], line, "pending rank up");

    tokens = nextRecord(in, line, "abilities");
    requireTokens(tokens, 2, line);
    const std::size_t abilityCount = toCount(tokens[1], line, "ability count");
    for (std::size_t i = 0; i < abilityCount; ++i) {
        std::vector<std::string> record = nextRecord(in, line, "ability");
        requireTokens(record, 3, line);
        robot.abilities.push_back(
            {decode(record[1]), toInt(record[2], line, "ability level")});
    }

    tokens = nextRecord(in, line, "statuses");
    requireTokens(tokens, 2, line);
    const std::size_t statusCount = toCount(tokens[1], line, "status count");
    for (std::size_t i = 0; i < statusCount; ++i) {
        std::vector<std::string> record = nextRecord(in, line, "status");
        std::size_t index = 1;
        robot.statuses.push_back(readStatus(record, index, line));
        if (index != record.size()) {
            throw std::invalid_argument("line " + std::to_string(line) +
                                        ": unexpected values at the end of the status");
        }
    }

    tokens = nextRecord(in, line, "items");
    requireTokens(tokens, 2, line);
    const std::size_t itemCount = toCount(tokens[1], line, "item count");
    for (std::size_t i = 0; i < itemCount; ++i) {
        std::vector<std::string> record = nextRecord(in, line, "item");
        requireTokens(record, 2, line);
        robot.items.push_back(decode(record[1]));
    }
    return robot;
}

GameSnapshot SnapshotReader::read(std::istream& in) const {
    int line = 0;
    GameSnapshot snapshot;

    std::vector<std::string> tokens = nextRecord(in, line, "ROBOTS_SAVE");
    requireTokens(tokens, 2, line);
    if (tokens[1] != "1") {
        throw std::invalid_argument("line " + std::to_string(line) +
                                    ": unsupported save version '" + tokens[1] + "'");
    }

    tokens = nextRecord(in, line, "mode");
    requireTokens(tokens, 2, line);
    std::optional<GameMode> mode = names_.parseGameMode(tokens[1]);
    if (!mode) {
        throw std::invalid_argument("line " + std::to_string(line) +
                                    ": unknown game mode '" + tokens[1] + "'");
    }
    snapshot.mode = *mode;

    tokens = nextRecord(in, line, "totalLevels");
    requireTokens(tokens, 2, line);
    snapshot.totalLevels = toInt(tokens[1], line, "total levels");

    tokens = nextRecord(in, line, "level");
    requireTokens(tokens, 2, line);
    snapshot.levelNumber = toInt(tokens[1], line, "level number");

    tokens = nextRecord(in, line, "difficulty");
    if (tokens.size() < 3) {
        throw std::invalid_argument("line " + std::to_string(line) +
                                    ": 'difficulty' needs a level and a modifier count");
    }
    std::optional<Difficulty::Level> level = names_.parseDifficultyLevel(tokens[1]);
    if (!level) {
        throw std::invalid_argument("line " + std::to_string(line) +
                                    ": unknown difficulty '" + tokens[1] + "'");
    }
    snapshot.difficultyLevel = *level;
    const std::size_t modifierCount = toCount(tokens[2], line, "modifier count");
    requireTokens(tokens, 3 + modifierCount, line);
    for (std::size_t i = 0; i < modifierCount; ++i) {
        std::optional<Difficulty::Modifier> modifier =
            names_.parseModifier(tokens[3 + i]);
        if (!modifier) {
            throw std::invalid_argument("line " + std::to_string(line) +
                                        ": unknown modifier '" + tokens[3 + i] + "'");
        }
        snapshot.modifiers.push_back(*modifier);
    }

    tokens = nextRecord(in, line, "turn");
    requireTokens(tokens, 2, line);
    snapshot.turn = toInt(tokens[1], line, "turn");

    tokens = nextRecord(in, line, "enemyRank");
    requireTokens(tokens, 2, line);
    snapshot.enemyRank = toInt(tokens[1], line, "enemy rank");

    tokens = nextRecord(in, line, "abilityUsed");
    requireTokens(tokens, 2, line);
    snapshot.abilityUsedThisTurn = toFlag(tokens[1], line, "ability used");

    tokens = nextRecord(in, line, "playerIndex");
    requireTokens(tokens, 2, line);
    snapshot.playerIndex = toInt(tokens[1], line, "player index");

    tokens = nextRecord(in, line, "field");
    requireTokens(tokens, 3, line);
    snapshot.fieldWidth = toInt(tokens[1], line, "field width");
    snapshot.fieldHeight = toInt(tokens[2], line, "field height");
    const long long cellCount =
        static_cast<long long>(snapshot.fieldWidth) * snapshot.fieldHeight;
    if (snapshot.fieldWidth < 1 || snapshot.fieldHeight < 1 || cellCount > kMaxCount) {
        throw std::invalid_argument("line " + std::to_string(line) +
                                    ": the field size is out of range");
    }
    for (long long i = 0; i < cellCount; ++i) {
        snapshot.cells.push_back(readCell(in, line));
    }

    tokens = nextRecord(in, line, "factories");
    requireTokens(tokens, 2, line);
    const std::size_t factoryCount = toCount(tokens[1], line, "factory count");
    for (std::size_t i = 0; i < factoryCount; ++i) {
        std::vector<std::string> record = nextRecord(in, line, "factory");
        requireTokens(record, 5, line);
        snapshot.factories.push_back({toInt(record[1], line, "factory x"),
                                      toInt(record[2], line, "factory y"),
                                      toInt(record[3], line, "factory interval"),
                                      toInt(record[4], line, "factory counter")});
    }

    tokens = nextRecord(in, line, "robots");
    requireTokens(tokens, 2, line);
    const std::size_t robotCount = toCount(tokens[1], line, "robot count");
    for (std::size_t i = 0; i < robotCount; ++i) {
        snapshot.robots.push_back(readRobot(in, line));
    }

    nextRecord(in, line, "end");

    std::string rest;
    while (std::getline(in, rest)) {
        ++line;
        if (rest.find_first_not_of(kWhitespace) != std::string::npos) {
            throw std::invalid_argument("line " + std::to_string(line) +
                                        ": unexpected text after 'end'");
        }
    }
    return snapshot;
}
