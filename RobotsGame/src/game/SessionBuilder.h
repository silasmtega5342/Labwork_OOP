#pragma once

#include <memory>

#include "abilities/AbilityCatalog.h"
#include "game/Difficulty.h"
#include "game/EnemyFactory.h"
#include "logging/ILogger.h"
#include "levels/Level.h"
#include "game/LevelSession.h"
#include "entities/Robot.h"

class SessionBuilder {
private:
    Difficulty difficulty_;
    ILogger& logger_;
    EnemyFactory enemyFactory_;

public:
    SessionBuilder(const Difficulty& difficulty, ILogger& logger);

    std::unique_ptr<LevelSession> build(Level level, Robot player,
                                        const AbilityCatalog& catalog) const;
};
