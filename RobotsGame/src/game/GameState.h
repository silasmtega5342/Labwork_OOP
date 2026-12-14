#pragma once

#include <vector>

#include "entities/Factory.h"
#include "entities/Field.h"
#include "entities/Position.h"
#include "entities/Robot.h"

class GameState {
private:
    Field field_;
    std::vector<Robot> robots_;
    std::vector<Factory> factories_;
    int playerIndex_;
    int turn_;

public:
    GameState(Field field, std::vector<Robot> robots,
              std::vector<Factory> factories, int playerIndex, int turn = 1);

    Field& field() { return field_; }
    const Field& field() const { return field_; }

    std::vector<Robot>& robots() { return robots_; }
    const std::vector<Robot>& robots() const { return robots_; }

    std::vector<Factory>& factories() { return factories_; }
    const std::vector<Factory>& factories() const { return factories_; }

    Robot& player() { return robots_[playerIndex_]; }
    const Robot& player() const { return robots_[playerIndex_]; }
    int playerIndex() const { return playerIndex_; }

    int turn() const { return turn_; }
    void advanceTurn() { ++turn_; }

    int findRobotAt(Position p) const;
    const Robot* robotAt(Position p) const;
    const Robot* robotByIndex(int index) const;
    bool factoryAt(Position p) const;

    bool isCellFree(Position p) const;

    bool allEnemiesDead() const;
    bool playerIsDead() const;
};
