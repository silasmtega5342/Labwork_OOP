#pragma once

#include <optional>
#include <random>

#include "game/GameMode.h"
#include "levels/Level.h"
#include "levels/RandomLevelBuilder.h"

class InfiniteLevelGenerator {
private:
    RandomLevelBuilder builder_;

public:
    explicit InfiniteLevelGenerator(unsigned seed = std::random_device{}())
        : builder_(seed) {
    }

    bool hasLevel(int levelNumber) const {
        return levelNumber >= 1;
    }

    Level generate(int levelNumber) {
        return builder_.build(levelNumber);
    }

    std::optional<int> totalLevels() const {
        return std::nullopt;
    }

    GameMode mode() const {
        return GameMode::Endless;
    }
};
