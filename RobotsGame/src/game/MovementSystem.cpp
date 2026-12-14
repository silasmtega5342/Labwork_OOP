#include "game/MovementSystem.h"

MovementSystem::MovementSystem(GameState& state) : state_(state) {
}

MoveResult MovementSystem::blocked(MoveResult::Outcome outcome, Position at) const {
    return {outcome, at, at, -1, ""};
}

MoveResult MovementSystem::tryMove(int robotIndex, int dx, int dy) {
    Robot& robot = state_.robots()[robotIndex];
    const Position start{robot.x(), robot.y()};

    if (dx == 0 && dy == 0) return blocked(MoveResult::Outcome::NoDirection, start);
    if (!robot.isAlive() || !robot.canMove()) {
        return blocked(MoveResult::Outcome::Immobilized, start);
    }

    int budget = robot.speed();
    MoveResult result = blocked(MoveResult::Outcome::NoDirection, start);
    bool moved = false;

    while (budget > 0) {
        Position next{robot.x() + dx, robot.y() + dy};

        MoveResult::Outcome failure = MoveResult::Outcome::Moved;
        if (!state_.field().inBounds(next)) {
            failure = MoveResult::Outcome::OutOfBounds;
        } else if (!state_.field().isPassable(next)) {
            failure = MoveResult::Outcome::Wall;
        } else if (state_.factoryAt(next)) {
            failure = MoveResult::Outcome::Factory;
        } else if (state_.field().cost(next) > budget) {
            failure = MoveResult::Outcome::TooSlow;
        }

        if (failure != MoveResult::Outcome::Moved) {
            if (!moved) result = blocked(failure, start);
            break;
        }

        int otherIndex = state_.findRobotAt(next);
        if (otherIndex != -1) {
            std::string interaction = robot.interact(state_.robots()[otherIndex]);
            result = {MoveResult::Outcome::Interacted, start,
                      Position{robot.x(), robot.y()}, otherIndex, interaction};
            return result;
        }

        robot.setPosition(next.x, next.y);
        state_.field().cellAt(next).onEnter(robot);
        budget -= state_.field().cost(next);
        moved = true;
        result = {MoveResult::Outcome::Moved, start, next, -1, ""};
    }

    return result;
}
