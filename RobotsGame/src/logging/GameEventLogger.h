#pragma once

#include <optional>
#include <string>

#include "abilities/AbilityResult.h"
#include "game/Difficulty.h"
#include "saving/EnumNames.h"
#include "abilities/IAbility.h"
#include "logging/ILogger.h"
#include "game/MoveResult.h"
#include "entities/Position.h"
#include "entities/Robot.h"

class GameEventLogger {
private:
    ILogger& logger_;
    EnumNames names_;

    std::string at(Position p) const;
    std::string located(const Robot& robot) const;
    std::string prefix(int turn) const;

public:
    explicit GameEventLogger(ILogger& logger);

    void moved(int turn, const Robot& actor, const MoveResult& result,
               const Robot* other);
    void waited(int turn, const Robot& actor);
    void abilityUsed(int turn, const Robot& actor, const IAbility& ability,
                     const std::optional<Position>& target);
    void abilityRejected(int turn, const Robot& actor, const IAbility& ability,
                         AbilityResult result,
                         const std::optional<Position>& target);
    void abilityLimitReached(int turn);
    void cursorBlocked(int turn, Position attempted);
    void rankedUp(int turn, const Robot& robot);
    void rewardChosen(int turn, const std::string& reward);
    void randomStatusApplied(int turn, const std::string& statusName);
    void spawned(int turn, Position factory, Position at, int rank);

    void levelStarted(int number, const std::optional<int>& total,
                      const Difficulty& difficulty);
    void levelCleared(int number);
    void gameWon(int number);
    void gameLost(int number);
    void gameRestored(int number, int turn);
};
