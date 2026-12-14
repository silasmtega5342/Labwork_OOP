#pragma once

#include <optional>

#include "input/Command.h"
#include "game/Difficulty.h"
#include "game/GameMode.h"
#include "game/LevelSession.h"

class IGame {
public:
    enum class Status {
        Running,
        LevelCleared,
        Won,
        Lost
    };

    virtual ~IGame() = default;

    virtual void execute(Command command) = 0;

    virtual Status status() const = 0;
    virtual const LevelSession& session() const = 0;
    virtual int levelNumber() const = 0;
    virtual std::optional<int> totalLevels() const = 0;
    virtual GameMode mode() const = 0;
    virtual const Difficulty& difficulty() const = 0;
};
