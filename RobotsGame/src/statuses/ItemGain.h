#pragma once

#include "statuses/IStatus.h"

class ItemGain : public IStatus {
public:
    ItemGain() = default;

    std::string name() const override { return "ItemGain"; }

    void onApply(Robot&, const IStatus&) override {}
    void onTurnStart(Robot& robot) override;
    void onTurnEnd(Robot&) override {}
    void onAbilityAttempted(Robot&) override {}

    bool isExpired() const override { return expired_; }

    std::unique_ptr<IStatus> clone() const override {
        return std::make_unique<ItemGain>();
    }

    std::vector<int> parameters() const override { return {}; }

    std::unique_ptr<IStatus> withParameters(
            const std::vector<int>& parameters) const override {
        if (!parameters.empty()) return nullptr;
        return std::make_unique<ItemGain>();
    }

private:
    bool expired_ = false;
};
