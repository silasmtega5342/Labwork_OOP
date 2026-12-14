#include "items/AttackBuffItem.h"

#include "statuses/AttackBuff.h"
#include "entities/Robot.h"

void AttackBuffItem::use(Robot& robot) {
    robot.applyStatus(std::make_unique<AttackBuff>(10, 3));
}
