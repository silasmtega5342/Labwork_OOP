#pragma once

#include <optional>
#include <random>

#include "game/GameMode.h"
#include "levels/Level.h"
#include "levels/RandomLevelBuilder.h"

template <int LevelCount>
class RandomLevelGenerator {
    static_assert(LevelCount >= 1, "There must be at least one level");

private:
    RandomLevelBuilder builder_;

public:
    explicit RandomLevelGenerator(unsigned seed = std::random_device{}())
        : builder_(seed) {
    }

    bool hasLevel(int levelNumber) const {
        return levelNumber >= 1 && levelNumber <= LevelCount;
    }

    Level generate(int levelNumber) {
        return builder_.build(levelNumber);
    }

    std::optional<int> totalLevels() const {
        return LevelCount;
    }

    GameMode mode() const {
        return GameMode::Random;
    }
};
