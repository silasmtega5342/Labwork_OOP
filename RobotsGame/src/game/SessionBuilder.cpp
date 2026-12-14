#include "game/SessionBuilder.h"

#include <utility>
#include <vector>

SessionBuilder::SessionBuilder(const Difficulty& difficulty, ILogger& logger)
    : difficulty_(difficulty),
      logger_(logger),
      enemyFactory_(difficulty.enemyStrengthPercent()) {
}

std::unique_ptr<LevelSession> SessionBuilder::build(
        Level level, Robot player, const AbilityCatalog& catalog) const {
    player.setPosition(level.playerStart().x, level.playerStart().y);

    const int enemyRank = level.enemyRank();

    std::vector<Robot> robots;
    robots.push_back(std::move(player));
    for (const Position& position : level.enemyPositions()) {
        robots.push_back(enemyFactory_.createEnemy(position, enemyRank));
    }

    Field field = level.releaseField();
    std::vector<Factory> factories = level.releaseFactories();

    const int playerIndex = 0;
    return std::make_unique<LevelSession>(
        std::move(field), std::move(robots), std::move(factories),
        playerIndex, enemyRank, catalog, difficulty_, logger_);
}
