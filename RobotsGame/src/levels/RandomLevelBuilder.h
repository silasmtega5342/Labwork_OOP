#pragma once

#include <random>
#include <vector>

#include "entities/Factory.h"
#include "entities/Field.h"
#include "levels/Level.h"
#include "entities/Position.h"

class RandomLevelBuilder {
private:
    static constexpr int kBaseSize = 10;
    static constexpr int kMaxSize = 20;
    static constexpr int kMaxEnemies = 8;
    static constexpr int kMaxFactories = 3;
    static constexpr int kBaseSpawnInterval = 7;
    static constexpr int kMinSpawnInterval = 3;
    static constexpr int kMinFactoryDistance = 5;
    static constexpr int kMinEnemyDistance = 6;
    static constexpr int kPlacementAttempts = 60;

    std::mt19937 random_;

    int randomInt(int low, int high);

    void scatterCells(Field& field, Position start, Cell::Type type, int count);

    bool insideAnyFactory(const std::vector<Factory>& factories, Position p) const;
    std::vector<std::vector<bool>> reachableCells(
        const Field& field, const std::vector<Factory>& factories,
        Position start) const;
    bool spawnCellsReachable(const Field& field,
                             const std::vector<Factory>& factories,
                             Position start) const;
    bool canPlaceFactory(const Field& field,
                         const std::vector<Factory>& factories,
                         const Factory& candidate, Position start) const;

    std::vector<Factory> placeFactories(const Field& field, Position start,
                                        int levelNumber);
    std::vector<Position> placeEnemies(const Field& field,
                                       const std::vector<Factory>& factories,
                                       Position start, int levelNumber);

public:
    explicit RandomLevelBuilder(unsigned seed);

    Level build(int levelNumber);
};
