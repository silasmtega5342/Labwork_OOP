#pragma once

#include "items/IItem.h"

class HealthPotion : public IItem {
public:
    HealthPotion() = default;

    std::string name() const override { return "Health Potion"; }
    void use(Robot& robot) override;

    std::unique_ptr<IItem> clone() const override {
        return std::make_unique<HealthPotion>();
    }
};
