#include "game/EnemyController.h"

#include <cstdlib>

EnemyController::EnemyController(GameState& state, MovementSystem& movement,
                                 GameEventLogger& log)
    : state_(state), movement_(movement), log_(log) {
}

void EnemyController::takeTurns() {
    if (!state_.player().isAlive()) return;

    for (int i = 0; i < static_cast<int>(state_.robots().size()); ++i) {
        const Robot& robot = state_.robots()[i];
        if (!robot.isEnemy() || !robot.isAlive()) continue;
        takeTurn(i);
    }
}

void EnemyController::takeTurn(int robotIndex) {
    useAbilities(robotIndex);
    moveTowardPlayer(robotIndex);
}

void EnemyController::useAbilities(int robotIndex) {
    const std::size_t abilityCount = state_.robots()[robotIndex].abilities().size();

    for (std::size_t i = 0; i < abilityCount; ++i) {
        AbilityRole role = state_.robots()[robotIndex].abilities()[i]->role();

        switch (role) {
            case AbilityRole::Heal:
                useHealingAbility(robotIndex, i);
                break;
            case AbilityRole::Movement:
                useMovementAbility(robotIndex, i);
                break;
            case AbilityRole::Attack:
                break;
        }
    }
}

void EnemyController::useHealingAbility(int robotIndex,
                                        std::size_t abilityIndex) {
    Robot& robot = state_.robots()[robotIndex];

    while (robot.health() < robot.maximumHealth()) {
        if (robot.useAbility(abilityIndex, state_, std::nullopt) !=
            AbilityResult::Used) {
            break;
        }
        log_.abilityUsed(state_.turn(), robot, *robot.abilities()[abilityIndex],
                         std::nullopt);
    }
}

void EnemyController::useMovementAbility(int robotIndex,
                                         std::size_t abilityIndex) {
    Robot& robot = state_.robots()[robotIndex];
    const int range = robot.abilities()[abilityIndex]->range();

    while (true) {
        std::optional<Position> target = findTeleportTarget(robot, range);
        if (!target) break;
        if (robot.useAbility(abilityIndex, state_, target) != AbilityResult::Used) {
            break;
        }
        log_.abilityUsed(state_.turn(), robot, *robot.abilities()[abilityIndex],
                         target);
    }
}

std::optional<Position> EnemyController::findTeleportTarget(
        const Robot& robot, int range) const {
    const Position self{robot.x(), robot.y()};
    const Position playerPosition{state_.player().x(), state_.player().y()};

    int bestDistance = self.manhattan(playerPosition);
    std::optional<Position> best;

    for (int dy = -range; dy <= range; ++dy) {
        for (int dx = -range; dx <= range; ++dx) {
            Position candidate{self.x + dx, self.y + dy};

            if (self.manhattan(candidate) > range) continue;
            if (!state_.isCellFree(candidate)) continue;

            int distance = candidate.manhattan(playerPosition);
            if (distance < bestDistance) {
                bestDistance = distance;
                best = candidate;
            }
        }
    }
    return best;
}

void EnemyController::moveTowardPlayer(int robotIndex) {
    const Robot& player = state_.player();
    const Robot& enemy = state_.robots()[robotIndex];

    int dx = player.x() - enemy.x();
    int dy = player.y() - enemy.y();

    int stepX = (dx > 0) - (dx < 0);
    int stepY = (dy > 0) - (dy < 0);

    MoveResult result;
    if (std::abs(dx) >= std::abs(dy)) {
        result = movement_.tryMove(robotIndex, stepX, 0);
        if (!result.succeeded()) result = movement_.tryMove(robotIndex, 0, stepY);
    } else {
        result = movement_.tryMove(robotIndex, 0, stepY);
        if (!result.succeeded()) result = movement_.tryMove(robotIndex, stepX, 0);
    }

    log_.moved(state_.turn(), enemy, result,
               state_.robotByIndex(result.otherIndex));
}
