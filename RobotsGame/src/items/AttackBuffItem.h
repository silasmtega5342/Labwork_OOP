#pragma once

#include "items/IItem.h"

class AttackBuffItem : public IItem {
public:
    AttackBuffItem() = default;

    std::string name() const override { return "Attack Buff"; }
    void use(Robot& robot) override;

    std::unique_ptr<IItem> clone() const override {
        return std::make_unique<AttackBuffItem>();
    }
};
