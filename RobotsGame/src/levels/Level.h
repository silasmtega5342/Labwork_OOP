#pragma once

#include <string>
#include <utility>
#include <vector>

#include "entities/Factory.h"
#include "entities/Field.h"
#include "entities/Position.h"

class Level {
private:
    Field field_;
    std::vector<Position> enemyPositions_;
    std::vector<Factory> factories_;
    Position playerStart_;
    int enemyRank_;

    std::string describe(Position p) const;

public:
    Level(Field field, std::vector<Position> enemyPositions,
          std::vector<Factory> factories, Position playerStart, int enemyRank);

    const Field& field() const { return field_; }
    const std::vector<Position>& enemyPositions() const { return enemyPositions_; }
    const std::vector<Factory>& factories() const { return factories_; }
    Position playerStart() const { return playerStart_; }
    int enemyRank() const { return enemyRank_; }

    Field releaseField() { return std::move(field_); }
    std::vector<Factory> releaseFactories() { return std::move(factories_); }
};
