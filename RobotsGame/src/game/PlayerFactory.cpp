#include "game/PlayerFactory.h"

#include <utility>

Robot PlayerFactory::createPlayer(std::unique_ptr<IAbility> startingAbility) const {
    Robot player(kMaxHealth, kAttack, kMaxEnergy, kSpeed,
                 kExperienceToRankUp, Robot::Faction::Player);
    player.addAbility(std::move(startingAbility));
    return player;
}
