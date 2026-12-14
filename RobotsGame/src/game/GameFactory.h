#pragma once

#include <memory>
#include <string>

#include "abilities/AbilityCatalog.h"
#include "game/Difficulty.h"
#include "game/GameMode.h"
#include "saving/GameSnapshot.h"
#include "game/IGame.h"
#include "logging/ILogger.h"
#include "entities/Robot.h"
#include "saving/SnapshotRestorer.h"

class GameFactory {
private:
    static constexpr int kRandomLevelCount = 5;

    const AbilityCatalog& catalog_;
    ILogger& logger_;
    std::string levelsFilePath_;
    SnapshotRestorer restorer_;

public:
    GameFactory(const AbilityCatalog& catalog, ILogger& logger,
                const std::string& levelsFilePath);

    int randomLevelCount() const { return kRandomLevelCount; }

    std::unique_ptr<IGame> createNew(GameMode mode, const Difficulty& difficulty,
                                     Robot player) const;

    std::unique_ptr<IGame> restore(const GameSnapshot& snapshot) const;
};
