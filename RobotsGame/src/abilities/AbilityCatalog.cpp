#include "abilities/AbilityCatalog.h"

#include "abilities/AreaStrike.h"
#include "abilities/Heal.h"
#include "abilities/RangedStrike.h"
#include "abilities/Teleport.h"

AbilityCatalog::AbilityCatalog() {
    prototypes_.push_back(std::make_unique<AreaStrike>());
    prototypes_.push_back(std::make_unique<RangedStrike>());
    prototypes_.push_back(std::make_unique<Heal>());
    prototypes_.push_back(std::make_unique<Teleport>());
}

std::string AbilityCatalog::name(std::size_t index) const {
    if (index >= prototypes_.size()) return "";
    return prototypes_[index]->name();
}

std::unique_ptr<IAbility> AbilityCatalog::create(std::size_t index) const {
    if (index >= prototypes_.size()) return nullptr;
    return prototypes_[index]->clone();
}

std::unique_ptr<IAbility> AbilityCatalog::createByName(const std::string& name) const {
    for (const auto& prototype : prototypes_) {
        if (prototype->name() == name) return prototype->clone();
    }
    return nullptr;
}
