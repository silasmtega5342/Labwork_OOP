#pragma once

#include <string>

#include "saving/GameSnapshot.h"
#include "game/IGame.h"
#include "saving/SnapshotCapture.h"
#include "saving/SnapshotReader.h"
#include "saving/SnapshotValidator.h"
#include "saving/SnapshotWriter.h"

class SaveManager {
private:
    SnapshotCapture capture_;
    SnapshotWriter writer_;
    SnapshotReader reader_;
    SnapshotValidator validator_;

public:
    void save(const IGame& game, const std::string& path) const;

    GameSnapshot load(const std::string& path) const;
};
