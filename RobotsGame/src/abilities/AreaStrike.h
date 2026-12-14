#pragma once

#include "abilities/IAbility.h"

class AreaStrike : public IAbility {
public:
    std::string name() const override { return "Area Strike"; }
    AbilityRole role() const override { return AbilityRole::Attack; }
    int energyCost() const override { return cost_; }
    int range() const override { return radius_; }
    bool needsTarget() const override { return false; }
    int level() const override { return level_; }

    bool use(Robot& user, GameState& state,
             const std::optional<Position>& target) override;

    std::unique_ptr<IAbility> clone() const override;
    bool upgrade() override;

private:
    int damage_ = 15;
    int radius_ = 1;
    int cost_   = 20;
    int level_  = 0;
};
