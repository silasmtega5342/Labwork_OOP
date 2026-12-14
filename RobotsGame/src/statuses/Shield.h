#pragma once

#include "statuses/IStatus.h"

class Shield : public IStatus {
public:
    explicit Shield(int amount) : amount_(amount) {}

    std::string name() const override { return "Shield"; }

    void onApply(Robot&, const IStatus& incoming) override {
        if (auto* other = dynamic_cast<const Shield*>(&incoming)) {
            amount_ += other->amount_;
        }
    }

    void onTurnStart(Robot&) override {}
    void onTurnEnd(Robot&) override {}
    void onAbilityAttempted(Robot&) override {}

    int absorbDamage(int damage) override {
        if (damage <= 0) return 0;
        int absorbed = amount_ < damage ? amount_ : damage;
        amount_ -= absorbed;
        return absorbed;
    }

    bool isExpired() const override { return amount_ <= 0; }

    int amount() const { return amount_; }

    std::unique_ptr<IStatus> clone() const override {
        return std::make_unique<Shield>(amount_);
    }

    std::vector<int> parameters() const override { return {amount_}; }

    std::unique_ptr<IStatus> withParameters(
            const std::vector<int>& parameters) const override {
        if (parameters.size() != 1 || parameters[0] < 1) return nullptr;
        return std::make_unique<Shield>(parameters[0]);
    }

private:
    int amount_;
};
