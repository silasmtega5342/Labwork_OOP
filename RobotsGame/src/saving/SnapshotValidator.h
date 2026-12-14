#pragma once

#include <string>
#include <vector>

#include "abilities/AbilityCatalog.h"
#include "saving/EnumNames.h"
#include "saving/GameSnapshot.h"
#include "items/ItemRegistry.h"
#include "statuses/StatusRegistry.h"

class SnapshotValidator {
private:
    static constexpr int kMaxRobots = 500;
    static constexpr int kMaxStat = 1000000;
    static constexpr int kMaxRank = 1000;
    static constexpr int kMaxSpeed = 100;

    AbilityCatalog abilities_;
    StatusRegistry statuses_;
    ItemRegistry items_;
    EnumNames names_;

    void validateGeneral(const GameSnapshot& snapshot) const;
    void validateField(const GameSnapshot& snapshot) const;
    void validateFactories(const GameSnapshot& snapshot) const;
    void validateRobots(const GameSnapshot& snapshot) const;
    void validateRobot(const GameSnapshot& snapshot,
                       const GameSnapshot::RobotData& robot,
                       std::size_t index) const;
    void validateStatuses(const std::vector<GameSnapshot::StatusData>& statuses,
                          const std::string& where, bool allowDuplicates) const;

    bool inBounds(const GameSnapshot& snapshot, int x, int y) const;
    bool isWall(const GameSnapshot& snapshot, int x, int y) const;
    bool insideFactory(const GameSnapshot& snapshot, int x, int y) const;

public:
    void validate(const GameSnapshot& snapshot) const;
};
