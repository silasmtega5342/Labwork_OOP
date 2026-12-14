#pragma once

#include <cstdlib>

struct Position {
    int x = 0;
    int y = 0;

    int manhattan(const Position& other) const {
        return std::abs(x - other.x) + std::abs(y - other.y);
    }

    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Position& other) const {
        return !(*this == other);
    }
};
