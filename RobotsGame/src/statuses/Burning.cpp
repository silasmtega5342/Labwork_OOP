#include "statuses/Burning.h"

#include "entities/Robot.h"

Burning::Burning(int turns, int damagePerTurn)
    : turnsLeft_(turns),
      damagePerTurn_(damagePerTurn) {
}

void Burning::onApply(Robot&, const IStatus& incoming) {
    if (auto* other = dynamic_cast<const Burning*>(&incoming)) {
        turnsLeft_ += other->turnsLeft_;
    }
}

void Burning::onTurnEnd(Robot& robot) {
    if (turnsLeft_ > 0) {
        robot.takeDamage(damagePerTurn_);
        --turnsLeft_;
    }
}

std::unique_ptr<IStatus> Burning::clone() const {
    return std::make_unique<Burning>(turnsLeft_, damagePerTurn_);
}

std::vector<int> Burning::parameters() const {
    return {turnsLeft_, damagePerTurn_};
}

std::unique_ptr<IStatus> Burning::withParameters(
        const std::vector<int>& parameters) const {
    if (parameters.size() != 2) return nullptr;
    if (parameters[0] < 1 || parameters[1] < 0) return nullptr;
    return std::make_unique<Burning>(parameters[0], parameters[1]);
}
