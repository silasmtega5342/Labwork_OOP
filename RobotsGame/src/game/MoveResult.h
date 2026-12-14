#pragma once

#include <string>

#include "entities/Position.h"

struct MoveResult {
    enum class Outcome {
        Moved,
        Interacted,
        Immobilized,
        OutOfBounds,
        Wall,
        Factory,
        TooSlow,
        NoDirection
    };

    Outcome outcome;
    Position from;
    Position to;
    int otherIndex;
    std::string interaction;

    bool succeeded() const {
        return outcome == Outcome::Moved || outcome == Outcome::Interacted;
    }
};
