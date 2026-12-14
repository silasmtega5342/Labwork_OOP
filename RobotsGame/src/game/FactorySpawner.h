#pragma once

#include "game/EnemyFactory.h"
#include "logging/GameEventLogger.h"
#include "game/GameState.h"

class FactorySpawner {
private:
    GameState& state_;
    const EnemyFactory& enemyFactory_;
    int enemyRank_;
    GameEventLogger& log_;

public:
    FactorySpawner(GameState& state, const EnemyFactory& enemyFactory,
                   int enemyRank, GameEventLogger& log);

    void spawnEnemies();
};
