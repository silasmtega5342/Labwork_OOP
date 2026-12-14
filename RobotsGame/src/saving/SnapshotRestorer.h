#pragma once

#include <memory>
#include <vector>

#include "abilities/AbilityCatalog.h"
#include "game/Difficulty.h"
#include "entities/Factory.h"
#include "entities/Field.h"
#include "saving/GameSnapshot.h"
#include "logging/ILogger.h"
#include "items/ItemRegistry.h"
#include "game/LevelSession.h"
#include "entities/Robot.h"
#include "statuses/StatusRegistry.h"

class SnapshotRestorer {
private:
    const AbilityCatalog& abilities_;
    StatusRegistry statuses_;
    ItemRegistry items_;

    std::unique_ptr<IStatus> restoreStatus(const GameSnapshot::StatusData& data) const;
    Field restoreField(const GameSnapshot& snapshot) const;
    std::vector<Factory> restoreFactories(const GameSnapshot& snapshot) const;
    Robot restoreRobot(const GameSnapshot::RobotData& data) const;

public:
    explicit SnapshotRestorer(const AbilityCatalog& abilities);

    Difficulty restoreDifficulty(const GameSnapshot& snapshot) const;

    std::unique_ptr<LevelSession> restoreSession(const GameSnapshot& snapshot,
                                                 const Difficulty& difficulty,
                                                 ILogger& logger) const;
};
