#pragma once

#include <cstddef>
#include <optional>

#include "logging/GameEventLogger.h"
#include "game/GameState.h"
#include "game/MovementSystem.h"

class EnemyController {
private:
    GameState& state_;
    MovementSystem& movement_;
    GameEventLogger& log_;

public:
    EnemyController(GameState& state, MovementSystem& movement,
                    GameEventLogger& log);

    void takeTurns();

private:
    void takeTurn(int robotIndex);
    void useAbilities(int robotIndex);
    void useHealingAbility(int robotIndex, std::size_t abilityIndex);
    void useMovementAbility(int robotIndex, std::size_t abilityIndex);
    void moveTowardPlayer(int robotIndex);

    std::optional<Position> findTeleportTarget(const Robot& robot,
                                               int range) const;
};
