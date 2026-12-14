#pragma once

#include <random>

#include "game/Difficulty.h"

class DifficultyBuilder {
private:
    std::mt19937 random_;

public:
    explicit DifficultyBuilder(unsigned seed = std::random_device{}());

    Difficulty build(Difficulty::Level level);
};
