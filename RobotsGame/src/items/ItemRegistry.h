#pragma once

#include <memory>
#include <string>
#include <vector>

#include "items/IItem.h"

class ItemRegistry {
private:
    std::vector<std::unique_ptr<IItem>> prototypes_;

public:
    ItemRegistry();

    std::unique_ptr<IItem> createByName(const std::string& name) const;
};
