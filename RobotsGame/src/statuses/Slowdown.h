#pragma once

#include <algorithm>

#include "statuses/IStatus.h"

class Slowdown : public IStatus {
public:
    explicit Slowdown(int turns = 1) : turnsLeft_(std::max(1, turns)) {}

    Slowdown(int turns, bool justApplied)
        : turnsLeft_(std::max(1, turns)), justApplied_(justApplied) {}

    std::string name() const override { return "Slowdown"; }

    void onApply(Robot&, const IStatus& incoming) override {
        if (auto* other = dynamic_cast<const Slowdown*>(&incoming)) {
            turnsLeft_ += other->turnsLeft_;
        }
    }

    void onTurnStart(Robot&) override {}

    void onTurnEnd(Robot&) override {
        if (justApplied_) {
            justApplied_ = false;
            return;
        }
        --turnsLeft_;
    }

    void onAbilityAttempted(Robot&) override {}

    bool blocksMovement() const override { return true; }
    bool isExpired() const override { return turnsLeft_ <= 0; }

    std::unique_ptr<IStatus> clone() const override {
        return std::make_unique<Slowdown>(*this);
    }

    std::vector<int> parameters() const override {
        return {turnsLeft_, justApplied_ ? 1 : 0};
    }

    std::unique_ptr<IStatus> withParameters(
            const std::vector<int>& parameters) const override {
        if (parameters.size() != 2) return nullptr;
        if (parameters[0] < 1) return nullptr;
        if (parameters[1] != 0 && parameters[1] != 1) return nullptr;
        return std::make_unique<Slowdown>(parameters[0], parameters[1] == 1);
    }

private:
    int turnsLeft_;
    bool justApplied_ = true;
};
