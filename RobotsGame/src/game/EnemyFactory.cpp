#include "game/EnemyFactory.h"

#include <algorithm>
#include <cstdlib>
#include <memory>

#include "abilities/Heal.h"
#include "abilities/Teleport.h"

EnemyFactory::EnemyFactory(int strengthPercent)
    : strengthPercent_(std::max(1, strengthPercent)) {
}

Robot EnemyFactory::createEnemy(Position position, int rank) const {
    const int health = std::max(1, kMaxHealth * strengthPercent_ / 100);
    const int attack = std::max(1, kAttack * strengthPercent_ / 100);

    Robot enemy(health, attack, kMaxEnergy, kSpeed,
                kExperienceToRankUp, Robot::Faction::Enemy);
    enemy.setPosition(position.x, position.y);

    while (enemy.rank() < rank) {
        enemy.addExperience(enemy.experienceToRankUp());
    }

    if (std::rand() % 2 == 0) {
        enemy.addAbility(std::make_unique<Heal>());
    } else {
        enemy.addAbility(std::make_unique<Teleport>());
    }
    return enemy;
}
