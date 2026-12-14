#pragma once

#include "abilities/IAbility.h"

class Heal : public IAbility {
public:
    std::string name() const override { return "Heal"; }
    AbilityRole role() const override { return AbilityRole::Heal; }
    int energyCost() const override { return cost_; }
    int range() const override { return 0; }
    bool needsTarget() const override { return false; }
    int level() const override { return level_; }

    bool use(Robot& user, GameState& state,
             const std::optional<Position>& target) override;

    std::unique_ptr<IAbility> clone() const override;
    bool upgrade() override;

private:
    int heal_  = 30;
    int cost_  = 15;
    int level_ = 0;
};
