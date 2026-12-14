#pragma once

#include "game/GameState.h"
#include "game/MoveResult.h"

class MovementSystem {
private:
    GameState& state_;

    MoveResult blocked(MoveResult::Outcome outcome, Position at) const;

public:
    explicit MovementSystem(GameState& state);

    MoveResult tryMove(int robotIndex, int dx, int dy);
};
