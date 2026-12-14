#pragma once

#include "statuses/IStatus.h"

class AttackBuff : public IStatus {
public:
    AttackBuff(int bonus, int turns)
        : bonus_(bonus), turnsLeft_(turns) {}

    std::string name() const override { return "AttackBuff"; }

    void onApply(Robot&, const IStatus& incoming) override {
        if (auto* other = dynamic_cast<const AttackBuff*>(&incoming)) {
            turnsLeft_ += other->turnsLeft_;
        }
    }

    void onTurnStart(Robot&) override {}
    void onTurnEnd(Robot&) override { --turnsLeft_; }
    void onAbilityAttempted(Robot&) override {}

    bool isExpired() const override { return turnsLeft_ <= 0; }

    int amount() const { return bonus_; }

    std::unique_ptr<IStatus> clone() const override {
        return std::make_unique<AttackBuff>(bonus_, turnsLeft_);
    }

    std::vector<int> parameters() const override { return {bonus_, turnsLeft_}; }

    std::unique_ptr<IStatus> withParameters(
            const std::vector<int>& parameters) const override {
        if (parameters.size() != 2) return nullptr;
        if (parameters[0] < 0 || parameters[1] < 1) return nullptr;
        return std::make_unique<AttackBuff>(parameters[0], parameters[1]);
    }

private:
    int bonus_;
    int turnsLeft_;
};
