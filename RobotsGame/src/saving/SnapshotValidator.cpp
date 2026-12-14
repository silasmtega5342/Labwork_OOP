#include "saving/SnapshotValidator.h"

#include <set>
#include <stdexcept>

void SnapshotValidator::validate(const GameSnapshot& snapshot) const {
    validateGeneral(snapshot);
    validateField(snapshot);
    validateFactories(snapshot);
    validateRobots(snapshot);
}

bool SnapshotValidator::inBounds(const GameSnapshot& snapshot, int x, int y) const {
    return x >= 0 && x < snapshot.fieldWidth && y >= 0 && y < snapshot.fieldHeight;
}

bool SnapshotValidator::isWall(const GameSnapshot& snapshot, int x, int y) const {
    const std::size_t index =
        static_cast<std::size_t>(y) * static_cast<std::size_t>(snapshot.fieldWidth) +
        static_cast<std::size_t>(x);
    return snapshot.cells[index].type == Cell::Type::Wall;
}

bool SnapshotValidator::insideFactory(const GameSnapshot& snapshot, int x, int y) const {
    for (const GameSnapshot::FactoryData& factory : snapshot.factories) {
        if (x >= factory.x && x < factory.x + 2 && y >= factory.y && y < factory.y + 2) {
            return true;
        }
    }
    return false;
}

void SnapshotValidator::validateGeneral(const GameSnapshot& snapshot) const {
    if (snapshot.levelNumber < 1) {
        throw std::invalid_argument("the level number must be at least 1");
    }

    if (snapshot.mode == GameMode::Endless) {
        if (snapshot.totalLevels != 0) {
            throw std::invalid_argument("the endless mode has no level count");
        }
    } else {
        if (snapshot.totalLevels < 1) {
            throw std::invalid_argument("the level count must be at least 1");
        }
        if (snapshot.levelNumber > snapshot.totalLevels) {
            throw std::invalid_argument(
                "the level number is higher than the level count");
        }
    }

    std::set<Difficulty::Modifier> seen;
    for (Difficulty::Modifier modifier : snapshot.modifiers) {
        if (!seen.insert(modifier).second) {
            throw std::invalid_argument("a difficulty modifier is listed twice");
        }
    }

    if (snapshot.turn < 1) {
        throw std::invalid_argument("the turn number must be at least 1");
    }
    if (snapshot.enemyRank < 1 || snapshot.enemyRank > kMaxRank) {
        throw std::invalid_argument("the enemy rank is out of range");
    }
}

void SnapshotValidator::validateStatuses(
        const std::vector<GameSnapshot::StatusData>& statuses,
        const std::string& where, bool allowDuplicates) const {
    std::set<std::string> names;
    for (const GameSnapshot::StatusData& status : statuses) {
        if (!statuses_.restore(status.name, status.parameters)) {
            throw std::invalid_argument(where + ": status '" + status.name +
                                        "' is unknown or has invalid values");
        }
        if (!names.insert(status.name).second && !allowDuplicates) {
            throw std::invalid_argument(where + ": status '" + status.name +
                                        "' appears twice");
        }
    }
}

void SnapshotValidator::validateField(const GameSnapshot& snapshot) const {
    if (snapshot.fieldWidth < 5 || snapshot.fieldWidth > 30 ||
        snapshot.fieldHeight < 5 || snapshot.fieldHeight > 30) {
        throw std::invalid_argument("the field size must be between 5 and 30");
    }

    const std::size_t expected = static_cast<std::size_t>(snapshot.fieldWidth) *
                                 static_cast<std::size_t>(snapshot.fieldHeight);
    if (snapshot.cells.size() != expected) {
        throw std::invalid_argument("the field has the wrong number of cells");
    }

    for (std::size_t i = 0; i < snapshot.cells.size(); ++i) {
        const GameSnapshot::CellData& cell = snapshot.cells[i];
        const std::string where =
            "cell (" + std::to_string(i % static_cast<std::size_t>(snapshot.fieldWidth)) +
            ", " + std::to_string(i / static_cast<std::size_t>(snapshot.fieldWidth)) + ")";

        if (cell.statuses.size() > 2) {
            throw std::invalid_argument(where + " has more than two statuses");
        }
        if (cell.type == Cell::Type::Wall && !cell.statuses.empty()) {
            throw std::invalid_argument(where + " is a wall with a status");
        }
        validateStatuses(cell.statuses, where, true);
    }
}

void SnapshotValidator::validateFactories(const GameSnapshot& snapshot) const {
    for (std::size_t i = 0; i < snapshot.factories.size(); ++i) {
        const GameSnapshot::FactoryData& factory = snapshot.factories[i];
        const std::string where = "factory " + std::to_string(i + 1);

        if (factory.interval < 1 || factory.interval > kMaxStat) {
            throw std::invalid_argument(where + ": invalid spawn interval");
        }
        if (factory.turnsSinceSpawn < 0 || factory.turnsSinceSpawn >= factory.interval) {
            throw std::invalid_argument(where + ": invalid spawn counter");
        }

        for (int dy = 0; dy < 2; ++dy) {
            for (int dx = 0; dx < 2; ++dx) {
                const int x = factory.x + dx;
                const int y = factory.y + dy;
                if (!inBounds(snapshot, x, y) || isWall(snapshot, x, y)) {
                    throw std::invalid_argument(where + " does not fit on the field");
                }
                for (std::size_t j = 0; j < i; ++j) {
                    const GameSnapshot::FactoryData& other = snapshot.factories[j];
                    if (x >= other.x && x < other.x + 2 && y >= other.y &&
                        y < other.y + 2) {
                        throw std::invalid_argument(where + " overlaps another factory");
                    }
                }
            }
        }
    }
}

void SnapshotValidator::validateRobot(const GameSnapshot& snapshot,
                                      const GameSnapshot::RobotData& robot,
                                      std::size_t index) const {
    const std::string where = "robot " + std::to_string(index + 1);

    if (robot.maxHealth < 1 || robot.maxHealth > kMaxStat) {
        throw std::invalid_argument(where + ": invalid maximum health");
    }
    if (robot.health < 0 || robot.health > robot.maxHealth) {
        throw std::invalid_argument(where + ": health is outside 0..maximum");
    }
    if (robot.attack < 0 || robot.attack > kMaxStat) {
        throw std::invalid_argument(where + ": invalid attack");
    }
    if (robot.maxEnergy < 0 || robot.maxEnergy > kMaxStat) {
        throw std::invalid_argument(where + ": invalid maximum energy");
    }
    if (robot.energy < 0 || robot.energy > robot.maxEnergy) {
        throw std::invalid_argument(where + ": energy is outside 0..maximum");
    }
    if (robot.speed < 1 || robot.speed > kMaxSpeed) {
        throw std::invalid_argument(where + ": invalid speed");
    }
    if (robot.rank < 1 || robot.rank > kMaxRank) {
        throw std::invalid_argument(where + ": invalid rank");
    }
    if (robot.experienceToRankUp < 1 || robot.experienceToRankUp > kMaxStat) {
        throw std::invalid_argument(where + ": invalid experience goal");
    }
    if (robot.experience < 0 || robot.experience >= robot.experienceToRankUp) {
        throw std::invalid_argument(where + ": experience is outside 0..goal");
    }

    if (robot.health > 0) {
        if (!inBounds(snapshot, robot.x, robot.y)) {
            throw std::invalid_argument(where + " is outside the field");
        }
        if (isWall(snapshot, robot.x, robot.y)) {
            throw std::invalid_argument(where + " stands in a wall");
        }
        if (insideFactory(snapshot, robot.x, robot.y)) {
            throw std::invalid_argument(where + " stands inside a factory");
        }
    }

    if (robot.pendingRankUp && robot.faction != Robot::Faction::Player) {
        throw std::invalid_argument(where + ": only the player can have a rank-up choice");
    }

    if (robot.abilities.size() > 16) {
        throw std::invalid_argument(where + ": too many abilities");
    }
    std::set<std::string> abilityNames;
    for (const GameSnapshot::AbilityData& data : robot.abilities) {
        std::unique_ptr<IAbility> ability = abilities_.createByName(data.name);
        if (!ability) {
            throw std::invalid_argument(where + ": unknown ability '" + data.name + "'");
        }
        if (!abilityNames.insert(data.name).second) {
            throw std::invalid_argument(where + ": ability '" + data.name +
                                        "' appears twice");
        }
        if (data.level < 0) {
            throw std::invalid_argument(where + ": negative ability level");
        }
        for (int i = 0; i < data.level; ++i) {
            if (!ability->upgrade()) {
                throw std::invalid_argument(where + ": ability '" + data.name +
                                            "' has an impossible level");
            }
        }
    }

    validateStatuses(robot.statuses, where, false);

    if (!robot.items.empty() && robot.faction != Robot::Faction::Player) {
        throw std::invalid_argument(where + ": only the player has items");
    }
    if (robot.items.size() > 1000) {
        throw std::invalid_argument(where + ": too many items");
    }
    for (const std::string& item : robot.items) {
        if (!items_.createByName(item)) {
            throw std::invalid_argument(where + ": unknown item '" + item + "'");
        }
    }
}

void SnapshotValidator::validateRobots(const GameSnapshot& snapshot) const {
    if (snapshot.robots.empty() ||
        snapshot.robots.size() > static_cast<std::size_t>(kMaxRobots)) {
        throw std::invalid_argument("the number of robots is out of range");
    }
    if (snapshot.playerIndex < 0 ||
        static_cast<std::size_t>(snapshot.playerIndex) >= snapshot.robots.size()) {
        throw std::invalid_argument("the player index is out of range");
    }

    int players = 0;
    int livingEnemies = 0;
    for (std::size_t i = 0; i < snapshot.robots.size(); ++i) {
        const GameSnapshot::RobotData& robot = snapshot.robots[i];
        validateRobot(snapshot, robot, i);

        if (robot.faction == Robot::Faction::Player) ++players;
        if (robot.faction == Robot::Faction::Enemy && robot.health > 0) ++livingEnemies;
    }

    const GameSnapshot::RobotData& player =
        snapshot.robots[static_cast<std::size_t>(snapshot.playerIndex)];
    if (players != 1 || player.faction != Robot::Faction::Player) {
        throw std::invalid_argument("there must be exactly one player robot");
    }
    if (player.health < 1) {
        throw std::invalid_argument("the player is already destroyed");
    }
    if (livingEnemies < 1) {
        throw std::invalid_argument("there are no enemies left on this level");
    }

    for (std::size_t i = 0; i < snapshot.robots.size(); ++i) {
        if (snapshot.robots[i].health < 1) continue;
        for (std::size_t j = 0; j < i; ++j) {
            if (snapshot.robots[j].health < 1) continue;
            if (snapshot.robots[i].x == snapshot.robots[j].x &&
                snapshot.robots[i].y == snapshot.robots[j].y) {
                throw std::invalid_argument(
                    "robots " + std::to_string(j + 1) + " and " +
                    std::to_string(i + 1) + " stand on the same cell");
            }
        }
    }
}
