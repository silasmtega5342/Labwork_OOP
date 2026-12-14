#pragma once

#include "abilities/IAbility.h"

class RangedStrike : public IAbility {
public:
    std::string name() const override { return "Ranged Strike"; }
    AbilityRole role() const override { return AbilityRole::Attack; }
    int energyCost() const override { return cost_; }
    int range() const override { return radius_; }
    bool needsTarget() const override { return true; }
    int level() const override { return level_; }

    bool use(Robot& user, GameState& state,
             const std::optional<Position>& target) override;

    std::unique_ptr<IAbility> clone() const override;
    bool upgrade() override;

private:
    int damage_ = 20;
    int radius_ = 3;
    int cost_   = 25;
    int level_  = 0;
};
