#pragma once

#include "items/IItem.h"

class EnergyPotion : public IItem {
public:
    EnergyPotion() = default;

    std::string name() const override { return "Energy Potion"; }
    void use(Robot& robot) override;

    std::unique_ptr<IItem> clone() const override {
        return std::make_unique<EnergyPotion>();
    }
};
