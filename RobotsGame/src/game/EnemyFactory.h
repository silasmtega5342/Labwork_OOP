#pragma once

#include "entities/Position.h"
#include "entities/Robot.h"

class EnemyFactory {
private:
    static constexpr int kMaxHealth = 60;
    static constexpr int kAttack = 8;
    static constexpr int kMaxEnergy = 40;
    static constexpr int kSpeed = 2;
    static constexpr int kExperienceToRankUp = 30;

    int strengthPercent_;

public:
    explicit EnemyFactory(int strengthPercent = 100);

    Robot createEnemy(Position position, int rank) const;
};
