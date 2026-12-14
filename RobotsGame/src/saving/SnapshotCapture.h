#pragma once

#include "saving/GameSnapshot.h"
#include "game/IGame.h"

class SnapshotCapture {
private:
    GameSnapshot::RobotData captureRobot(const Robot& robot, bool rankUpMenuOpen) const;
    GameSnapshot::StatusData captureStatus(const IStatus& status) const;

public:
    GameSnapshot capture(const IGame& game) const;
};
