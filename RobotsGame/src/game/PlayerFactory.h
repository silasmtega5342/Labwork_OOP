#pragma once

#include <memory>

#include "abilities/IAbility.h"
#include "entities/Robot.h"

class PlayerFactory {
private:
    static constexpr int kMaxHealth = 100;
    static constexpr int kAttack = 15;
    static constexpr int kMaxEnergy = 50;
    static constexpr int kSpeed = 4;
    static constexpr int kExperienceToRankUp = 30;

public:
    Robot createPlayer(std::unique_ptr<IAbility> startingAbility) const;
};
