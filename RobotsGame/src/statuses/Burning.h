#pragma once

#include "statuses/IStatus.h"

class Burning : public IStatus {
public:
    Burning(int turns, int damagePerTurn);

    std::string name() const override { return "Burning"; }

    void onApply(Robot&, const IStatus& incoming) override;
    void onTurnStart(Robot&) override {}
    void onTurnEnd(Robot& robot) override;
    void onAbilityAttempted(Robot&) override {}

    bool isExpired() const override { return turnsLeft_ <= 0; }

    std::unique_ptr<IStatus> clone() const override;

    std::vector<int> parameters() const override;
    std::unique_ptr<IStatus> withParameters(
        const std::vector<int>& parameters) const override;

private:
    int turnsLeft_;
    int damagePerTurn_;
};
