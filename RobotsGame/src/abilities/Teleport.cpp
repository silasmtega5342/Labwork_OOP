#include "abilities/Teleport.h"

#include "game/GameState.h"
#include "entities/Robot.h"

bool Teleport::use(Robot& user, GameState& state,
                   const std::optional<Position>& target) {
    if (!target) return false;

    Position userPos = {user.x(), user.y()};
    if (userPos.manhattan(*target) > radius_) return false;
    if (!state.isCellFree(*target)) return false;

    user.setPosition(target->x, target->y);
    state.field().cellAt(*target).onEnter(user);
    return true;
}

std::unique_ptr<IAbility> Teleport::clone() const {
    return std::make_unique<Teleport>(*this);
}

bool Teleport::upgrade() {
    if (level_ >= 3) return false;
    ++level_;
    cost_ -= 5;
    if (cost_ < 10) cost_ = 10;
    return true;
}
