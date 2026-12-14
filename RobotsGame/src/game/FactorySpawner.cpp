#include "game/FactorySpawner.h"

#include <utility>

FactorySpawner::FactorySpawner(GameState& state,
                               const EnemyFactory& enemyFactory,
                               int enemyRank, GameEventLogger& log)
    : state_(state),
      enemyFactory_(enemyFactory),
      enemyRank_(enemyRank),
      log_(log) {
}

void FactorySpawner::spawnEnemies() {
    for (Factory& factory : state_.factories()) {
        if (!factory.tick()) continue;

        for (const Position& candidate : factory.surroundingCells()) {
            if (!state_.isCellFree(candidate)) continue;

            state_.robots().push_back(
                enemyFactory_.createEnemy(candidate, enemyRank_));
            log_.spawned(state_.turn(), factory.origin(), candidate, enemyRank_);
            break;
        }
    }
}
