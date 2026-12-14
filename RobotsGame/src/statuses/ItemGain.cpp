#include "statuses/ItemGain.h"

#include <cstdlib>

#include "items/AttackBuffItem.h"
#include "items/EnergyPotion.h"
#include "items/HealthPotion.h"
#include "items/Inventory.h"
#include "entities/Robot.h"

void ItemGain::onTurnStart(Robot& robot) {
    if (expired_) return;

    if (!robot.isPlayer() || !robot.inventory()) {
        expired_ = true;
        return;
    }

    switch (std::rand() % 3) {
        case 0: robot.inventory()->add(std::make_unique<HealthPotion>());  break;
        case 1: robot.inventory()->add(std::make_unique<EnergyPotion>());  break;
        case 2: robot.inventory()->add(std::make_unique<AttackBuffItem>()); break;
    }
    expired_ = true;
}
