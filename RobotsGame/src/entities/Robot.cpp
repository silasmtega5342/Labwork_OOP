#include "entities/Robot.h"

#include <algorithm>
#include <string>
#include <utility>

#include "statuses/AttackBuff.h"
#include "items/Inventory.h"

Robot::Robot(int maxHealth, int attack, int maxEnergy, int speed,
             int expToRankUp, Faction faction)
    : health_(maxHealth),
      maxHealth_(maxHealth),
      baseAttack_(attack),
      energy_(maxEnergy),
      maxEnergy_(maxEnergy),
      speed_(speed),
      experience_(0),
      experienceToRankUp_(expToRankUp),
      rank_(1),
      faction_(faction),
      x_(0),
      y_(0) {
    grantInventoryIfPlayer();
}

void Robot::setHealth(int value) {
    health_ = std::clamp(value, 0, maxHealth_);
}

void Robot::setEnergy(int value) {
    energy_ = std::clamp(value, 0, maxEnergy_);
}

void Robot::setExperience(int value) {
    experience_ = std::max(0, value);
    checkRankUp();
}

void Robot::addExperience(int amount) {
    setExperience(experience_ + amount);
}

void Robot::setPosition(int x, int y) {
    x_ = x;
    y_ = y;
}

int Robot::attack() const {
    int bonus = 0;
    for (const auto& status : statuses_) {
        if (auto* buff = dynamic_cast<const AttackBuff*>(status.get())) {
            bonus += buff->amount();
        }
    }
    return baseAttack_ + bonus;
}

std::string Robot::interact(Robot& other) {
    if (isFriendlyTo(other)) {
        other.setHealth(other.health() + attack());
        return "healed";
    }

    other.takeDamage(attack());
    if (!other.isAlive()) {
        addExperience(20);
        return "killed";
    }
    return "attacked";
}

void Robot::checkRankUp() {
    while (experience_ >= experienceToRankUp_) {
        experience_ -= experienceToRankUp_;
        rank_ += 1;

        maxHealth_ += 10;
        health_ = maxHealth_;
        baseAttack_ += 2;
        maxEnergy_ += 5;
        energy_ = maxEnergy_;

        experienceToRankUp_ = experienceToRankUp_ * 3 / 2;

        if (isPlayer()) {
            pendingRankUpChoice_ = true;
        }
    }
}

int Robot::baseAttack() const { return baseAttack_; }

int Robot::health() const { return health_; }
int Robot::maximumHealth() const { return maxHealth_; }
int Robot::energy() const { return energy_; }
int Robot::maximumEnergy() const { return maxEnergy_; }
int Robot::speed() const { return speed_; }
int Robot::experience() const { return experience_; }
int Robot::experienceToRankUp() const { return experienceToRankUp_; }
int Robot::rank() const { return rank_; }
Robot::Faction Robot::faction() const { return faction_; }
int Robot::x() const { return x_; }
int Robot::y() const { return y_; }

bool Robot::isAlive() const { return health_ > 0; }
bool Robot::isEnemy() const { return faction_ == Faction::Enemy; }
bool Robot::isPlayer() const { return faction_ == Faction::Player; }

bool Robot::isFriendlyTo(const Robot& other) const {
    return isEnemy() == other.isEnemy();
}

std::string Robot::description() const {
    std::string kind = "ally";
    if (isPlayer()) kind = "player";
    if (isEnemy()) kind = "enemy";
    return kind + " (rank " + std::to_string(rank_) + ")";
}

void Robot::takeDamage(int damage) {
    if (damage <= 0) return;

    for (auto& status : statuses_) {
        int absorbed = status->absorbDamage(damage);
        damage -= absorbed;
        if (damage <= 0) break;
    }

    if (damage > 0) {
        setHealth(health_ - damage);
    }
}

void Robot::applyStatus(std::unique_ptr<IStatus> status) {
    if (!status) return;

    for (auto& existing : statuses_) {
        if (existing->name() == status->name()) {
            existing->onApply(*this, *status);
            return;
        }
    }

    statuses_.push_back(std::move(status));
}

void Robot::clearStatuses() {
    statuses_.clear();
}

const std::vector<std::unique_ptr<IStatus>>& Robot::statuses() const {
    return statuses_;
}

void Robot::restoreEnergy() {
    energy_ = maxEnergy_;
}

void Robot::onTurnStart() {
    for (auto& status : statuses_) {
        status->onTurnStart(*this);
    }
}

void Robot::onTurnEnd() {
    for (auto& status : statuses_) {
        status->onTurnEnd(*this);
    }
    removeExpiredStatuses();
}

void Robot::removeExpiredStatuses() {
    statuses_.erase(
        std::remove_if(statuses_.begin(), statuses_.end(),
            [](const std::unique_ptr<IStatus>& s) { return s->isExpired(); }),
        statuses_.end());
}

bool Robot::canMove() const {
    for (const auto& status : statuses_) {
        if (status->blocksMovement()) return false;
    }
    return true;
}

bool Robot::canUseAbility() const {
    for (const auto& status : statuses_) {
        if (status->blocksAbility()) return false;
    }
    return true;
}

void Robot::addAbility(std::unique_ptr<IAbility> ability) {
    if (!ability) return;
    abilities_.push_back(std::move(ability));
}

std::vector<std::unique_ptr<IAbility>>& Robot::abilities() {
    return abilities_;
}

const std::vector<std::unique_ptr<IAbility>>& Robot::abilities() const {
    return abilities_;
}

void Robot::notifyAbilityAttempted() {
    for (auto& status : statuses_) {
        status->onAbilityAttempted(*this);
    }
    removeExpiredStatuses();
}

AbilityResult Robot::useAbility(std::size_t index, GameState& state,
                                const std::optional<Position>& target) {
    if (index >= abilities_.size()) return AbilityResult::UnknownAbility;

    IAbility& ability = *abilities_[index];
    if (energy_ < ability.energyCost()) return AbilityResult::NotEnoughEnergy;

    const bool allowed = canUseAbility();
    notifyAbilityAttempted();
    if (!allowed) return AbilityResult::Blocked;

    if (!ability.use(*this, state, target)) return AbilityResult::InvalidTarget;

    setEnergy(energy_ - ability.energyCost());
    return AbilityResult::Used;
}

Inventory* Robot::inventory() { return inventory_.get(); }
const Inventory* Robot::inventory() const { return inventory_.get(); }

void Robot::grantInventoryIfPlayer() {
    if (isPlayer() && !inventory_) {
        inventory_ = std::make_unique<Inventory>();
    }
}

bool Robot::hasPendingRankUpChoice() const { return pendingRankUpChoice_; }

void Robot::consumePendingRankUpChoice() { pendingRankUpChoice_ = false; }

void Robot::restoreProgress(int rank, int experience, int experienceToRankUp,
                            bool pendingRankUpChoice) {
    rank_ = rank;
    experience_ = experience;
    experienceToRankUp_ = experienceToRankUp;
    pendingRankUpChoice_ = pendingRankUpChoice;
}
