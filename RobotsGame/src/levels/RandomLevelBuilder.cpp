#include "levels/RandomLevelBuilder.h"

#include <algorithm>
#include <queue>
#include <utility>

RandomLevelBuilder::RandomLevelBuilder(unsigned seed) : random_(seed) {
}

int RandomLevelBuilder::randomInt(int low, int high) {
    return std::uniform_int_distribution<int>(low, high)(random_);
}

Level RandomLevelBuilder::build(int levelNumber) {
    const int size = std::min(kBaseSize + levelNumber, kMaxSize);
    Field field(size, size);
    const Position start{0, 0};

    const int cells = size * size;
    const int growth = std::min(levelNumber, 6);
    scatterCells(field, start, Cell::Type::Wall, cells * (6 + growth) / 100);
    scatterCells(field, start, Cell::Type::Slow, cells * (3 + growth) / 100);

    const int twoStatuses = std::min(2 + levelNumber, 12);
    const int oneStatus = std::min(15 + 2 * levelNumber, 35);
    field.scatterStatuses(random_, twoStatuses, oneStatus);

    std::vector<Factory> factories = placeFactories(field, start, levelNumber);
    std::vector<Position> enemies =
        placeEnemies(field, factories, start, levelNumber);

    return Level(std::move(field), std::move(enemies), std::move(factories),
                 start, levelNumber);
}

void RandomLevelBuilder::scatterCells(Field& field, Position start,
                                      Cell::Type type, int count) {
    for (int i = 0; i < count; ++i) {
        Position p{randomInt(0, field.width() - 1),
                   randomInt(0, field.height() - 1)};

        if (p.manhattan(start) <= 1) continue;
        if (field.cellType(p) != Cell::Type::Floor) continue;

        field.setCell(p, type);
    }
}

bool RandomLevelBuilder::insideAnyFactory(const std::vector<Factory>& factories,
                                          Position p) const {
    for (const Factory& factory : factories) {
        if (factory.occupies(p)) return true;
    }
    return false;
}

std::vector<std::vector<bool>> RandomLevelBuilder::reachableCells(
        const Field& field, const std::vector<Factory>& factories,
        Position start) const {
    std::vector<std::vector<bool>> reached(
        static_cast<std::size_t>(field.height()),
        std::vector<bool>(static_cast<std::size_t>(field.width()), false));

    if (!field.isPassable(start) || insideAnyFactory(factories, start)) {
        return reached;
    }

    const Position steps[] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

    std::queue<Position> queue;
    queue.push(start);
    reached[start.y][start.x] = true;

    while (!queue.empty()) {
        Position current = queue.front();
        queue.pop();

        for (const Position& step : steps) {
            Position next{current.x + step.x, current.y + step.y};
            if (!field.isPassable(next)) continue;
            if (insideAnyFactory(factories, next)) continue;
            if (reached[next.y][next.x]) continue;

            reached[next.y][next.x] = true;
            queue.push(next);
        }
    }
    return reached;
}

bool RandomLevelBuilder::spawnCellsReachable(
        const Field& field, const std::vector<Factory>& factories,
        Position start) const {
    const std::vector<std::vector<bool>> reached =
        reachableCells(field, factories, start);

    for (const Factory& factory : factories) {
        for (const Position& p : factory.surroundingCells()) {
            if (!field.isPassable(p)) continue;
            if (insideAnyFactory(factories, p)) continue;
            if (!reached[p.y][p.x]) return false;
        }
    }
    return true;
}

bool RandomLevelBuilder::canPlaceFactory(
        const Field& field, const std::vector<Factory>& factories,
        const Factory& candidate, Position start) const {
    if (candidate.origin().manhattan(start) < kMinFactoryDistance) return false;

    for (int dy = 0; dy < candidate.height(); ++dy) {
        for (int dx = 0; dx < candidate.width(); ++dx) {
            Position cell{candidate.origin().x + dx, candidate.origin().y + dy};
            if (!field.isPassable(cell)) return false;
            if (insideAnyFactory(factories, cell)) return false;
        }
    }
    return true;
}

std::vector<Factory> RandomLevelBuilder::placeFactories(const Field& field,
                                                        Position start,
                                                        int levelNumber) {
    std::vector<Factory> factories;

    const int wanted = std::min(1 + (levelNumber - 1) / 3, kMaxFactories);
    const int interval =
        std::max(kMinSpawnInterval, kBaseSpawnInterval - levelNumber / 2);

    for (int i = 0; i < wanted; ++i) {
        for (int attempt = 0; attempt < kPlacementAttempts; ++attempt) {
            Position origin{randomInt(1, field.width() - 3),
                            randomInt(1, field.height() - 3)};
            Factory candidate(origin, interval);

            if (!canPlaceFactory(field, factories, candidate, start)) continue;

            factories.push_back(candidate);
            if (spawnCellsReachable(field, factories, start)) break;
            factories.pop_back();
        }
    }
    return factories;
}

std::vector<Position> RandomLevelBuilder::placeEnemies(
        const Field& field, const std::vector<Factory>& factories,
        Position start, int levelNumber) {
    const std::vector<std::vector<bool>> reached =
        reachableCells(field, factories, start);

    std::vector<Position> far;
    std::vector<Position> near;
    for (int y = 0; y < field.height(); ++y) {
        for (int x = 0; x < field.width(); ++x) {
            Position p{x, y};
            if (!reached[y][x] || p == start) continue;

            if (p.manhattan(start) >= kMinEnemyDistance) {
                far.push_back(p);
            } else {
                near.push_back(p);
            }
        }
    }

    std::shuffle(far.begin(), far.end(), random_);
    std::shuffle(near.begin(), near.end(), random_);

    std::vector<Position> candidates = far;
    candidates.insert(candidates.end(), near.begin(), near.end());

    const std::size_t wanted =
        static_cast<std::size_t>(std::min(1 + levelNumber, kMaxEnemies));
    if (candidates.size() > wanted) candidates.resize(wanted);
    return candidates;
}
