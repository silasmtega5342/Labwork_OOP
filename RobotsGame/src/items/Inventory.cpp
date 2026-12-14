#include "items/Inventory.h"

#include "entities/Robot.h"

void Inventory::add(std::unique_ptr<IItem> item) {
    if (!item) return;
    items_.push_back(std::move(item));
}

bool Inventory::use(std::size_t index, Robot& robot) {
    if (index >= items_.size()) return false;
    items_[index]->use(robot);
    items_.erase(items_.begin() + static_cast<std::ptrdiff_t>(index));
    return true;
}

const IItem* Inventory::at(std::size_t index) const {
    if (index >= items_.size()) return nullptr;
    return items_[index].get();
}
