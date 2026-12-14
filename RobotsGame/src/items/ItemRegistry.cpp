#include "items/ItemRegistry.h"

#include "items/AttackBuffItem.h"
#include "items/EnergyPotion.h"
#include "items/HealthPotion.h"

ItemRegistry::ItemRegistry() {
    prototypes_.push_back(std::make_unique<HealthPotion>());
    prototypes_.push_back(std::make_unique<EnergyPotion>());
    prototypes_.push_back(std::make_unique<AttackBuffItem>());
}

std::unique_ptr<IItem> ItemRegistry::createByName(const std::string& name) const {
    for (const auto& prototype : prototypes_) {
        if (prototype->name() == name) return prototype->clone();
    }
    return nullptr;
}
