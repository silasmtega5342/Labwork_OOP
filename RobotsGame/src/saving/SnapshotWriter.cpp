#include "saving/SnapshotWriter.h"

#include <ostream>

std::string SnapshotWriter::encode(const std::string& text) const {
    std::string result = text;
    for (char& symbol : result) {
        if (symbol == ' ') symbol = '_';
    }
    return result;
}

void SnapshotWriter::writeStatus(std::ostream& out, const std::string& keyword,
                                 const GameSnapshot::StatusData& status) const {
    out << keyword << ' ' << encode(status.name) << ' ' << status.parameters.size();
    for (int value : status.parameters) {
        out << ' ' << value;
    }
    out << '\n';
}

void SnapshotWriter::write(const GameSnapshot& snapshot, std::ostream& out) const {
    out << "ROBOTS_SAVE 1\n";
    out << "mode " << names_.name(snapshot.mode) << '\n';
    out << "totalLevels " << snapshot.totalLevels << '\n';
    out << "level " << snapshot.levelNumber << '\n';

    out << "difficulty " << names_.name(snapshot.difficultyLevel) << ' '
        << snapshot.modifiers.size();
    for (Difficulty::Modifier modifier : snapshot.modifiers) {
        out << ' ' << names_.name(modifier);
    }
    out << '\n';

    out << "turn " << snapshot.turn << '\n';
    out << "enemyRank " << snapshot.enemyRank << '\n';
    out << "abilityUsed " << (snapshot.abilityUsedThisTurn ? 1 : 0) << '\n';
    out << "playerIndex " << snapshot.playerIndex << '\n';

    out << "field " << snapshot.fieldWidth << ' ' << snapshot.fieldHeight << '\n';
    for (const GameSnapshot::CellData& cell : snapshot.cells) {
        out << "cell " << names_.name(cell.type) << ' ' << cell.statuses.size();
        for (const GameSnapshot::StatusData& status : cell.statuses) {
            out << ' ' << encode(status.name) << ' ' << status.parameters.size();
            for (int value : status.parameters) {
                out << ' ' << value;
            }
        }
        out << '\n';
    }

    out << "factories " << snapshot.factories.size() << '\n';
    for (const GameSnapshot::FactoryData& factory : snapshot.factories) {
        out << "factory " << factory.x << ' ' << factory.y << ' '
            << factory.interval << ' ' << factory.turnsSinceSpawn << '\n';
    }

    out << "robots " << snapshot.robots.size() << '\n';
    for (const GameSnapshot::RobotData& robot : snapshot.robots) {
        out << "robot " << names_.name(robot.faction) << ' ' << robot.health << ' '
            << robot.maxHealth << ' ' << robot.attack << ' ' << robot.energy << ' '
            << robot.maxEnergy << ' ' << robot.speed << ' ' << robot.experience
            << ' ' << robot.experienceToRankUp << ' ' << robot.rank << ' '
            << robot.x << ' ' << robot.y << ' ' << (robot.pendingRankUp ? 1 : 0)
            << '\n';

        out << "abilities " << robot.abilities.size() << '\n';
        for (const GameSnapshot::AbilityData& ability : robot.abilities) {
            out << "ability " << encode(ability.name) << ' ' << ability.level << '\n';
        }

        out << "statuses " << robot.statuses.size() << '\n';
        for (const GameSnapshot::StatusData& status : robot.statuses) {
            writeStatus(out, "status", status);
        }

        out << "items " << robot.items.size() << '\n';
        for (const std::string& item : robot.items) {
            out << "item " << encode(item) << '\n';
        }
    }

    out << "end\n";
}
