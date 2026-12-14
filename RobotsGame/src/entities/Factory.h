#pragma once

#include <vector>

#include "entities/Position.h"

class Factory {
private:
    Position origin_;
    int width_;
    int height_;
    int spawnInterval_;
    int turnsSinceSpawn_;

public:
    Factory(Position origin, int spawnInterval);
    Factory(Position origin, int spawnInterval, int turnsSinceSpawn);

    Position origin() const { return origin_; }
    int width() const { return width_; }
    int height() const { return height_; }
    int spawnInterval() const { return spawnInterval_; }
    int turnsSinceSpawn() const { return turnsSinceSpawn_; }

    bool occupies(Position p) const;

    std::vector<Position> surroundingCells() const;

    bool tick();
};
