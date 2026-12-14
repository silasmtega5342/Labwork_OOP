#include "items/HealthPotion.h"
#include "entities/Robot.h"

void HealthPotion::use(Robot& robot) {
    robot.setHealth(robot.health() + 50);
}
