#pragma once

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "abilities/AbilityResult.h"
#include "abilities/IAbility.h"
#include "statuses/IStatus.h"
#include "entities/Position.h"
#include "items/Inventory.h"

class GameState;

class Robot {
public:
    enum class Faction { Player, Ally, Enemy };

private:
    int health_;
    int maxHealth_;
    int baseAttack_;
    int energy_;
    int maxEnergy_;
    int speed_;
    int experience_;
    int experienceToRankUp_;
    int rank_;
    Faction faction_;
    int x_;
    int y_;

    std::vector<std::unique_ptr<IAbility>> abilities_;
    std::vector<std::unique_ptr<IStatus>> statuses_;
    std::unique_ptr<Inventory> inventory_;

    bool pendingRankUpChoice_ = false;

public:
    Robot(int maxHealth, int attack, int maxEnergy, int speed,
          int expToRankUp, Faction faction);

    Robot(const Robot&) = delete;
    Robot& operator=(const Robot&) = delete;
    Robot(Robot&&) noexcept = default;
    Robot& operator=(Robot&&) noexcept = default;

    void setHealth(int value);
    void setEnergy(int value);
    void setExperience(int value);
    void addExperience(int amount);

    std::string interact(Robot& other);

    void setPosition(int x, int y);

    int health() const;
    int maximumHealth() const;
    int attack() const;
    int baseAttack() const;
    int energy() const;
    int maximumEnergy() const;
    int speed() const;
    int experience() const;
    int experienceToRankUp() const;
    int rank() const;
    Faction faction() const;
    int x() const;
    int y() const;

    bool isAlive() const;
    bool isEnemy() const;
    bool isPlayer() const;
    bool isFriendlyTo(const Robot& other) const;
    std::string description() const;

    void takeDamage(int damage);

    void applyStatus(std::unique_ptr<IStatus> status);
    void clearStatuses();
    const std::vector<std::unique_ptr<IStatus>>& statuses() const;
    void restoreEnergy();
    void onTurnStart();
    void onTurnEnd();
    bool canMove() const;
    bool canUseAbility() const;

    void addAbility(std::unique_ptr<IAbility> ability);
    std::vector<std::unique_ptr<IAbility>>& abilities();
    const std::vector<std::unique_ptr<IAbility>>& abilities() const;
    AbilityResult useAbility(std::size_t index, GameState& state,
                             const std::optional<Position>& target);

    Inventory* inventory();
    const Inventory* inventory() const;

    void grantInventoryIfPlayer();
    bool hasPendingRankUpChoice() const;
    void consumePendingRankUpChoice();

    void restoreProgress(int rank, int experience, int experienceToRankUp,
                         bool pendingRankUpChoice);

private:
    void checkRankUp();
    void notifyAbilityAttempted();
    void removeExpiredStatuses();
};
