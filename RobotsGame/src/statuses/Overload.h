#pragma once

#include "statuses/IStatus.h"

class Overload : public IStatus {
public:
    std::string name() const override { return "Overload"; }

    void onApply(Robot&, const IStatus&) override {}
    void onTurnStart(Robot&) override {}
    void onTurnEnd(Robot&) override {}
    void onAbilityAttempted(Robot&) override { active_ = false; }

    bool blocksAbility() const override { return active_; }
    bool isExpired() const override { return !active_; }

    std::unique_ptr<IStatus> clone() const override {
        auto copy = std::make_unique<Overload>();
        copy->active_ = active_;
        return copy;
    }

    std::vector<int> parameters() const override { return {}; }

    std::unique_ptr<IStatus> withParameters(
            const std::vector<int>& parameters) const override {
        if (!parameters.empty()) return nullptr;
        return std::make_unique<Overload>();
    }

private:
    bool active_ = true;
};
