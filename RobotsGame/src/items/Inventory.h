#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "items/IItem.h"

class Robot;

class Inventory {
public:
    Inventory() = default;

    void add(std::unique_ptr<IItem> item);

    bool use(std::size_t index, Robot& robot);

    std::size_t size() const { return items_.size(); }
    bool empty() const { return items_.empty(); }

    const IItem* at(std::size_t index) const;

private:
    std::vector<std::unique_ptr<IItem>> items_;
};
