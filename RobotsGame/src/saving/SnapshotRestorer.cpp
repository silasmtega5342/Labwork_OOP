#include "saving/SnapshotRestorer.h"

#include <set>
#include <stdexcept>
#include <utility>

#include "game/GameState.h"

SnapshotRestorer::SnapshotRestorer(const AbilityCatalog& abilities)
    : abilities_(abilities) {
}

Difficulty SnapshotRestorer::restoreDifficulty(const GameSnapshot& snapshot) const {
    return Difficulty(snapshot.difficultyLevel,
                      std::set<Difficulty::Modifier>(snapshot.modifiers.begin(),
                                                     snapshot.modifiers.end()));
}

std::unique_ptr<IStatus> SnapshotRestorer::restoreStatus(
        const GameSnapshot::StatusData& data) const {
    std::unique_ptr<IStatus> status = statuses_.restore(data.name, data.parameters);
    if (!status) {
        throw std::invalid_argument("cannot restore status '" + data.name + "'");
    }
    return status;
}

Field SnapshotRestorer::restoreField(const GameSnapshot& snapshot) const {
    Field field(snapshot.fieldWidth, snapshot.fieldHeight);

    for (int y = 0; y < snapshot.fieldHeight; ++y) {
        for (int x = 0; x < snapshot.fieldWidth; ++x) {
            const GameSnapshot::CellData& data =
                snapshot.cells[static_cast<std::size_t>(y * snapshot.fieldWidth + x)];
            const Position p{x, y};

            field.setCell(p, data.type);
            for (const GameSnapshot::StatusData& status : data.statuses) {
                field.cellAt(p).addStatus(restoreStatus(status));
            }
        }
    }
    return field;
}

std::vector<Factory> SnapshotRestorer::restoreFactories(
        const GameSnapshot& snapshot) const {
    std::vector<Factory> factories;
    for (const GameSnapshot::FactoryData& data : snapshot.factories) {
        factories.push_back(
            Factory(Position{data.x, data.y}, data.interval, data.turnsSinceSpawn));
    }
    return factories;
}

Robot SnapshotRestorer::restoreRobot(const GameSnapshot::RobotData& data) const {
    Robot robot(data.maxHealth, data.attack, data.maxEnergy, data.speed,
                data.experienceToRankUp, data.faction);

    robot.setPosition(data.x, data.y);
    robot.setHealth(data.health);
    robot.setEnergy(data.energy);
    robot.restoreProgress(data.rank, data.experience, data.experienceToRankUp,
                          data.pendingRankUp);

    for (const GameSnapshot::AbilityData& abilityData : data.abilities) {
        std::unique_ptr<IAbility> ability = abilities_.createByName(abilityData.name);
        if (!ability) {
            throw std::invalid_argument("cannot restore ability '" +
                                        abilityData.name + "'");
        }
        for (int i = 0; i < abilityData.level; ++i) {
            if (!ability->upgrade()) {
                throw std::invalid_argument("cannot restore the level of '" +
                                            abilityData.name + "'");
            }
        }
        robot.addAbility(std::move(ability));
    }

    for (const GameSnapshot::StatusData& status : data.statuses) {
        robot.applyStatus(restoreStatus(status));
    }

    for (const std::string& itemName : data.items) {
        std::unique_ptr<IItem> item = items_.createByName(itemName);
        if (!item || robot.inventory() == nullptr) {
            throw std::invalid_argument("cannot restore item '" + itemName + "'");
        }
        robot.inventory()->add(std::move(item));
    }
    return robot;
}

std::unique_ptr<LevelSession> SnapshotRestorer::restoreSession(
        const GameSnapshot& snapshot, const Difficulty& difficulty,
        ILogger& logger) const {
    Field field = restoreField(snapshot);
    std::vector<Factory> factories = restoreFactories(snapshot);

    std::vector<Robot> robots;
    for (const GameSnapshot::RobotData& data : snapshot.robots) {
        robots.push_back(restoreRobot(data));
    }

    GameState state(std::move(field), std::move(robots), std::move(factories),
                    snapshot.playerIndex, snapshot.turn);

    return std::make_unique<LevelSession>(std::move(state), snapshot.enemyRank,
                                          snapshot.abilityUsedThisTurn, abilities_,
                                          difficulty, logger);
}
