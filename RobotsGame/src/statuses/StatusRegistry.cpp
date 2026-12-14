#include "statuses/StatusRegistry.h"

#include "statuses/AttackBuff.h"
#include "statuses/Burning.h"
#include "statuses/ItemGain.h"
#include "statuses/Overload.h"
#include "statuses/Shield.h"
#include "statuses/Slowdown.h"

StatusRegistry::StatusRegistry() {
    prototypes_.push_back(std::make_unique<Slowdown>());
    prototypes_.push_back(std::make_unique<Burning>(1, 0));
    prototypes_.push_back(std::make_unique<Shield>(1));
    prototypes_.push_back(std::make_unique<Overload>());
    prototypes_.push_back(std::make_unique<AttackBuff>(0, 1));
    prototypes_.push_back(std::make_unique<ItemGain>());
}

std::unique_ptr<IStatus> StatusRegistry::restore(
        const std::string& name, const std::vector<int>& parameters) const {
    for (const auto& prototype : prototypes_) {
        if (prototype->name() != name) continue;

        std::unique_ptr<IStatus> status = prototype->withParameters(parameters);
        if (!status || status->isExpired()) return nullptr;
        return status;
    }
    return nullptr;
}
