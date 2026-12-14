#pragma once

#include <memory>
#include <string>
#include <vector>

class Robot;

class IStatus {
public:
    virtual ~IStatus() = default;

    virtual std::string name() const = 0;

    virtual void onApply(Robot& robot, const IStatus& incoming) = 0;
    virtual void onTurnStart(Robot& robot) = 0;
    virtual void onTurnEnd(Robot& robot) = 0;
    virtual void onAbilityAttempted(Robot& robot) = 0;

    virtual bool blocksMovement() const { return false; }
    virtual bool blocksAbility() const { return false; }
    virtual int absorbDamage(int damage) { (void)damage; return 0; }

    virtual bool isExpired() const = 0;
    virtual std::unique_ptr<IStatus> clone() const = 0;

    virtual std::vector<int> parameters() const = 0;
    virtual std::unique_ptr<IStatus> withParameters(
        const std::vector<int>& parameters) const = 0;
};
