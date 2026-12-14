#include "abilities/RangedStrike.h"

#include "statuses/Burning.h"
#include "game/GameState.h"
#include "entities/Robot.h"

bool RangedStrike::use(Robot& user, GameState& state,
                       const std::optional<Position>& target) {
    if (!target) return false;

    Position userPos = {user.x(), user.y()};
    if (userPos.manhattan(*target) > radius_) return false;

    for (Robot& other : state.robots()) {
        if (&other == &user) continue;
        if (!other.isAlive()) continue;

        Position otherPos = {other.x(), other.y()};
        if (otherPos != *target) continue;

        other.takeDamage(damage_);
        other.applyStatus(std::make_unique<Burning>(2, 5));
        return true;
    }
    return false;
}

std::unique_ptr<IAbility> RangedStrike::clone() const {
    return std::make_unique<RangedStrike>(*this);
}

bool RangedStrike::upgrade() {
    if (level_ >= 3) return false;
    ++level_;
    damage_ += 5;
    return true;
}
