#include "abilities/Heal.h"

#include "entities/Robot.h"
#include "statuses/Shield.h"

bool Heal::use(Robot& user, GameState& state,
               const std::optional<Position>& target) {
    (void)state;
    (void)target;

    int missing = user.maximumHealth() - user.health();
    int actual  = missing < heal_ ? missing : heal_;
    user.setHealth(user.health() + actual);

    int excess = heal_ - actual;
    if (excess > 0) {
        user.applyStatus(std::make_unique<Shield>(excess));
    }
    return true;
}

std::unique_ptr<IAbility> Heal::clone() const {
    return std::make_unique<Heal>(*this);
}

bool Heal::upgrade() {
    if (level_ >= 3) return false;
    ++level_;
    heal_ += 10;
    return true;
}
