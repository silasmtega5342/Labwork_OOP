#pragma once

#include "abilities/IAbility.h"

class Teleport : public IAbility {
public:
    std::string name() const override { return "Teleport"; }
    AbilityRole role() const override { return AbilityRole::Movement; }
    int energyCost() const override { return cost_; }
    int range() const override { return radius_; }
    bool needsTarget() const override { return true; }
    int level() const override { return level_; }

    bool use(Robot& user, GameState& state,
             const std::optional<Position>& target) override;

    std::unique_ptr<IAbility> clone() const override;
    bool upgrade() override;

private:
    int radius_ = 5;
    int cost_   = 30;
    int level_  = 0;
};
