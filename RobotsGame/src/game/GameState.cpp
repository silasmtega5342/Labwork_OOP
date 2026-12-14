#include "game/GameState.h"

#include <stdexcept>
#include <utility>

GameState::GameState(Field field, std::vector<Robot> robots,
                     std::vector<Factory> factories, int playerIndex, int turn)
    : field_(std::move(field)),
      robots_(std::move(robots)),
      factories_(std::move(factories)),
      playerIndex_(playerIndex),
      turn_(turn) {
    if (turn_ < 1) {
        throw std::invalid_argument("Turn number must be at least 1");
    }

    const bool indexValid =
        playerIndex_ >= 0 && playerIndex_ < static_cast<int>(robots_.size());
    if (!indexValid || !robots_[playerIndex_].isPlayer()) {
        throw std::invalid_argument("Player index must point to a player robot");
    }
}

int GameState::findRobotAt(Position p) const {
    for (int i = 0; i < static_cast<int>(robots_.size()); ++i) {
        if (robots_[i].isAlive() &&
            robots_[i].x() == p.x && robots_[i].y() == p.y) {
            return i;
        }
    }
    return -1;
}

const Robot* GameState::robotAt(Position p) const {
    int index = findRobotAt(p);
    if (index == -1) return nullptr;
    return &robots_[index];
}

const Robot* GameState::robotByIndex(int index) const {
    if (index < 0 || index >= static_cast<int>(robots_.size())) return nullptr;
    return &robots_[index];
}

bool GameState::factoryAt(Position p) const {
    for (const Factory& factory : factories_) {
        if (factory.occupies(p)) return true;
    }
    return false;
}

bool GameState::isCellFree(Position p) const {
    if (!field_.isPassable(p)) return false;
    if (factoryAt(p)) return false;
    return findRobotAt(p) == -1;
}

bool GameState::allEnemiesDead() const {
    for (const Robot& robot : robots_) {
        if (robot.isEnemy() && robot.isAlive()) return false;
    }
    return true;
}

bool GameState::playerIsDead() const {
    return !robots_[playerIndex_].isAlive();
}
