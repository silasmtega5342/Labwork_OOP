#include "entities/Factory.h"

#include <stdexcept>

Factory::Factory(Position origin, int spawnInterval)
    : Factory(origin, spawnInterval, 0) {
}

Factory::Factory(Position origin, int spawnInterval, int turnsSinceSpawn)
    : origin_(origin),
      width_(2),
      height_(2),
      spawnInterval_(spawnInterval),
      turnsSinceSpawn_(turnsSinceSpawn) {
    if (spawnInterval_ < 1) {
        throw std::invalid_argument("Spawn interval must be at least 1");
    }
    if (turnsSinceSpawn_ < 0 || turnsSinceSpawn_ >= spawnInterval_) {
        throw std::invalid_argument("Invalid factory spawn counter");
    }
}

bool Factory::occupies(Position p) const {
    return p.x >= origin_.x && p.x < origin_.x + width_ &&
           p.y >= origin_.y && p.y < origin_.y + height_;
}

std::vector<Position> Factory::surroundingCells() const {
    std::vector<Position> cells;
    for (int y = origin_.y - 1; y <= origin_.y + height_; ++y) {
        for (int x = origin_.x - 1; x <= origin_.x + width_; ++x) {
            Position p{x, y};
            if (!occupies(p)) cells.push_back(p);
        }
    }
    return cells;
}

bool Factory::tick() {
    turnsSinceSpawn_ += 1;
    if (turnsSinceSpawn_ >= spawnInterval_) {
        turnsSinceSpawn_ = 0;
        return true;
    }
    return false;
}
