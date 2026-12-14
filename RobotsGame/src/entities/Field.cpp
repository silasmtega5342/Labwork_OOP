#include "entities/Field.h"

#include <cstddef>
#include <stdexcept>

#include "statuses/StatusCatalog.h"

Field::Field(int width, int height)
    : width_(width), height_(height) {
    if (width < 5 || width > 30 || height < 5 || height > 30) {
        throw std::invalid_argument("Field size out of range");
    }

    cells_.resize(height);
    for (auto& row : cells_) {
        row.resize(width);
    }
}

bool Field::inBounds(Position p) const {
    return p.x >= 0 && p.x < width_ && p.y >= 0 && p.y < height_;
}

bool Field::isPassable(Position p) const {
    return inBounds(p) && cells_[p.y][p.x].isPassable();
}

int Field::cost(Position p) const {
    if (!inBounds(p)) return 0;
    return cells_[p.y][p.x].cost();
}

Cell::Type Field::cellType(Position p) const {
    return cells_[p.y][p.x].getType();
}

void Field::setCell(Position p, Cell::Type type) {
    if (!inBounds(p)) return;
    cells_[p.y][p.x] = Cell(type);
}

void Field::scatterStatuses(std::mt19937& random, int twoStatusesPercent,
                            int oneStatusPercent) {
    if (twoStatusesPercent < 0 || oneStatusPercent < 0 ||
        twoStatusesPercent + oneStatusPercent > 100) {
        throw std::invalid_argument("Invalid status percentages");
    }

    const StatusCatalog catalog;
    std::uniform_int_distribution<int> percent(0, 99);
    std::uniform_int_distribution<std::size_t> pick(0, catalog.size() - 1);

    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            Cell& cell = cells_[y][x];
            if (!cell.isPassable()) continue;

            const int roll = percent(random);
            int count = 0;
            if (roll < twoStatusesPercent) {
                count = 2;
            } else if (roll < twoStatusesPercent + oneStatusPercent) {
                count = 1;
            }

            for (int i = 0; i < count; ++i) {
                cell.addStatus(catalog.create(pick(random)));
            }
        }
    }
}
