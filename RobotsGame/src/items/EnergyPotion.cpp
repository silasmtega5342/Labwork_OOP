#include "items/EnergyPotion.h"
#include "entities/Robot.h"

void EnergyPotion::use(Robot& robot) {
    robot.setEnergy(robot.energy() + 30);
}
