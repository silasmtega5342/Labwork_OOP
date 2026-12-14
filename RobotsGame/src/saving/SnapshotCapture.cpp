#include "saving/SnapshotCapture.h"

GameSnapshot::StatusData SnapshotCapture::captureStatus(const IStatus& status) const {
    return {status.name(), status.parameters()};
}

GameSnapshot::RobotData SnapshotCapture::captureRobot(const Robot& robot,
                                                      bool rankUpMenuOpen) const {
    GameSnapshot::RobotData data;
    data.faction = robot.faction();
    data.health = robot.health();
    data.maxHealth = robot.maximumHealth();
    data.attack = robot.baseAttack();
    data.energy = robot.energy();
    data.maxEnergy = robot.maximumEnergy();
    data.speed = robot.speed();
    data.experience = robot.experience();
    data.experienceToRankUp = robot.experienceToRankUp();
    data.rank = robot.rank();
    data.x = robot.x();
    data.y = robot.y();
    data.pendingRankUp = robot.hasPendingRankUpChoice() ||
                         (robot.isPlayer() && rankUpMenuOpen);

    for (const auto& ability : robot.abilities()) {
        data.abilities.push_back({ability->name(), ability->level()});
    }
    for (const auto& status : robot.statuses()) {
        if (!status->isExpired()) {
            data.statuses.push_back(captureStatus(*status));
        }
    }
    if (robot.inventory() != nullptr) {
        for (std::size_t i = 0; i < robot.inventory()->size(); ++i) {
            data.items.push_back(robot.inventory()->at(i)->name());
        }
    }
    return data;
}

GameSnapshot SnapshotCapture::capture(const IGame& game) const {
    const LevelSession& session = game.session();

    GameSnapshot snapshot;
    snapshot.mode = game.mode();
    snapshot.totalLevels = game.totalLevels().value_or(0);
    snapshot.levelNumber = game.levelNumber();
    snapshot.difficultyLevel = game.difficulty().level();
    snapshot.modifiers.assign(game.difficulty().modifiers().begin(),
                              game.difficulty().modifiers().end());
    snapshot.turn = session.turn();
    snapshot.enemyRank = session.enemyRank();
    snapshot.abilityUsedThisTurn = session.abilityUsedThisTurn();
    snapshot.playerIndex = session.playerIndex();

    const Field& field = session.field();
    snapshot.fieldWidth = field.width();
    snapshot.fieldHeight = field.height();
    for (int y = 0; y < field.height(); ++y) {
        for (int x = 0; x < field.width(); ++x) {
            const Position p{x, y};
            GameSnapshot::CellData cell;
            cell.type = field.cellType(p);
            for (const auto& status : field.cellAt(p).statuses()) {
                cell.statuses.push_back(captureStatus(*status));
            }
            snapshot.cells.push_back(cell);
        }
    }

    for (const Factory& factory : session.factories()) {
        snapshot.factories.push_back({factory.origin().x, factory.origin().y,
                                      factory.spawnInterval(),
                                      factory.turnsSinceSpawn()});
    }

    const bool rankUpMenuOpen =
        session.mode() == LevelSession::Mode::ChoosingRankUp;
    for (const Robot& robot : session.robots()) {
        snapshot.robots.push_back(captureRobot(robot, rankUpMenuOpen));
    }
    return snapshot;
}
