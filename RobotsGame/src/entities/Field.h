#pragma once

#include <random>
#include <vector>

#include "entities/Cell.h"
#include "entities/Position.h"

class Field {
private:
    int width_;
    int height_;
    std::vector<std::vector<Cell>> cells_;

public:
    Field(int width, int height);

    int width() const { return width_; }
    int height() const { return height_; }

    bool inBounds(Position p) const;

    bool isPassable(Position p) const;
    int cost(Position p) const;

    Cell::Type cellType(Position p) const;

    void setCell(Position p, Cell::Type type);

    void scatterStatuses(std::mt19937& random, int twoStatusesPercent,
                         int oneStatusPercent);

    Cell& cellAt(Position p) { return cells_[p.y][p.x]; }
    const Cell& cellAt(Position p) const { return cells_[p.y][p.x]; }
};
