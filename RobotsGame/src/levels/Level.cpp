#include "levels/Level.h"

#include <stdexcept>
#include <string>
#include <utility>

std::string Level::describe(Position p) const {
    return "(" + std::to_string(p.x) + ", " + std::to_string(p.y) + ")";
}

Level::Level(Field field, std::vector<Position> enemyPositions,
             std::vector<Factory> factories, Position playerStart,
             int enemyRank)
    : field_(std::move(field)),
      enemyPositions_(std::move(enemyPositions)),
      factories_(std::move(factories)),
      playerStart_(playerStart),
      enemyRank_(enemyRank) {
    if (enemyRank_ < 1) {
        throw std::invalid_argument("enemy rank must be at least 1");
    }

    if (!field_.isPassable(playerStart_)) {
        throw std::invalid_argument(
            "player start " + describe(playerStart_) + " is not on a free cell");
    }

    for (std::size_t i = 0; i < factories_.size(); ++i) {
        const Factory& factory = factories_[i];

        for (int dy = 0; dy < factory.height(); ++dy) {
            for (int dx = 0; dx < factory.width(); ++dx) {
                Position cell{factory.origin().x + dx, factory.origin().y + dy};
                if (!field_.isPassable(cell)) {
                    throw std::invalid_argument(
                        "factory at " + describe(factory.origin()) +
                        " does not fit on the field");
                }
                if (cell == playerStart_) {
                    throw std::invalid_argument(
                        "factory at " + describe(factory.origin()) +
                        " covers the player start");
                }
                for (std::size_t j = 0; j < i; ++j) {
                    if (factories_[j].occupies(cell)) {
                        throw std::invalid_argument(
                            "factories at " + describe(factories_[j].origin()) +
                            " and " + describe(factory.origin()) + " overlap");
                    }
                }
            }
        }
    }

    for (std::size_t i = 0; i < enemyPositions_.size(); ++i) {
        const Position& enemy = enemyPositions_[i];

        if (!field_.isPassable(enemy)) {
            throw std::invalid_argument(
                "enemy at " + describe(enemy) + " is not on a free cell");
        }
        if (enemy == playerStart_) {
            throw std::invalid_argument(
                "enemy at " + describe(enemy) + " is on the player start");
        }
        for (const Factory& factory : factories_) {
            if (factory.occupies(enemy)) {
                throw std::invalid_argument(
                    "enemy at " + describe(enemy) + " is inside a factory");
            }
        }
        for (std::size_t j = 0; j < i; ++j) {
            if (enemyPositions_[j] == enemy) {
                throw std::invalid_argument(
                    "two enemies at " + describe(enemy));
            }
        }
    }
}
