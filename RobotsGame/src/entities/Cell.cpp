#include "entities/Cell.h"

#include <cstddef>
#include <cstdlib>

#include "entities/Robot.h"

Cell::Cell(Type type) : type_(type) {
}

Cell::Type Cell::getType() const {
    return type_;
}

bool Cell::isPassable() const {
    return type_ != Type::Wall;
}

int Cell::cost() const {
    if (type_ == Type::Wall) return 0;
    if (type_ == Type::Slow) return 2;
    return 1;
}

void Cell::addStatus(std::unique_ptr<IStatus> status) {
    if (!status) return;
    if (statuses_.size() >= 2) return;
    statuses_.push_back(std::move(status));
}

void Cell::onEnter(Robot& robot) {
    if (statuses_.empty()) return;

    for (const auto& s : statuses_) {
        robot.applyStatus(s->clone());
    }

    std::size_t idx =
        static_cast<std::size_t>(std::rand()) % statuses_.size();
    statuses_.erase(statuses_.begin() + static_cast<std::ptrdiff_t>(idx));
}
