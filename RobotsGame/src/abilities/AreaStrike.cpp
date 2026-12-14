#include "abilities/AreaStrike.h"

#include "game/GameState.h"
#include "statuses/Overload.h"
#include "entities/Robot.h"

bool AreaStrike::use(Robot& user, GameState& state,
                     const std::optional<Position>& target) {
    (void)target;

    Position center = {user.x(), user.y()};

    for (Robot& other : state.robots()) {
        if (&other == &user) continue;
        if (!other.isAlive()) continue;

        Position otherPos = {other.x(), other.y()};
        if (center.manhattan(otherPos) > radius_) continue;

        other.takeDamage(damage_);
        other.applyStatus(std::make_unique<Overload>());
    }
    return true;
}

std::unique_ptr<IAbility> AreaStrike::clone() const {
    return std::make_unique<AreaStrike>(*this);
}

bool AreaStrike::upgrade() {
    if (level_ >= 3) return false;
    ++level_;
    ++radius_;
    return true;
}
