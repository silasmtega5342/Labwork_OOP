#pragma once

#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>

#include "abilities/AbilityCatalog.h"
#include "input/Command.h"
#include "game/Difficulty.h"
#include "logging/GameEventLogger.h"
#include "game/GameMode.h"
#include "game/IGame.h"
#include "logging/ILogger.h"
#include "game/LevelSession.h"
#include "entities/Robot.h"
#include "game/SessionBuilder.h"

template <typename LevelGenerator>
class Game : public IGame {
private:
    LevelGenerator generator_;
    const AbilityCatalog& catalog_;
    Difficulty difficulty_;
    GameEventLogger log_;
    SessionBuilder sessionBuilder_;
    std::unique_ptr<LevelSession> session_;
    int levelNumber_;
    Status status_;

    void updateStatus();
    void startNextLevel();

public:
    Game(LevelGenerator generator, const AbilityCatalog& catalog,
         const Difficulty& difficulty, ILogger& logger, Robot player);

    Game(LevelGenerator generator, const AbilityCatalog& catalog,
         const Difficulty& difficulty, ILogger& logger,
         std::unique_ptr<LevelSession> session, int levelNumber);

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void execute(Command command) override;

    Status status() const override { return status_; }
    const LevelSession& session() const override { return *session_; }
    int levelNumber() const override { return levelNumber_; }
    std::optional<int> totalLevels() const override {
        return generator_.totalLevels();
    }
    GameMode mode() const override { return generator_.mode(); }
    const Difficulty& difficulty() const override { return difficulty_; }
};

template <typename LevelGenerator>
Game<LevelGenerator>::Game(LevelGenerator generator,
                           const AbilityCatalog& catalog,
                           const Difficulty& difficulty, ILogger& logger,
                           Robot player)
    : generator_(std::move(generator)),
      catalog_(catalog),
      difficulty_(difficulty),
      log_(logger),
      sessionBuilder_(difficulty, logger),
      session_(),
      levelNumber_(1),
      status_(Status::Running) {
    if (!generator_.hasLevel(1)) {
        throw std::invalid_argument("The game has no levels");
    }
    session_ = sessionBuilder_.build(generator_.generate(levelNumber_),
                                     std::move(player), catalog_);
    log_.levelStarted(levelNumber_, generator_.totalLevels(), difficulty_);
}

template <typename LevelGenerator>
Game<LevelGenerator>::Game(LevelGenerator generator,
                           const AbilityCatalog& catalog,
                           const Difficulty& difficulty, ILogger& logger,
                           std::unique_ptr<LevelSession> session,
                           int levelNumber)
    : generator_(std::move(generator)),
      catalog_(catalog),
      difficulty_(difficulty),
      log_(logger),
      sessionBuilder_(difficulty, logger),
      session_(std::move(session)),
      levelNumber_(levelNumber),
      status_(Status::Running) {
    if (!session_) {
        throw std::invalid_argument("The game has no level to continue");
    }
    if (!generator_.hasLevel(levelNumber_)) {
        throw std::invalid_argument("The saved level does not exist");
    }
    log_.gameRestored(levelNumber_, session_->turn());
}

template <typename LevelGenerator>
void Game<LevelGenerator>::execute(Command command) {
    if (status_ == Status::Running) {
        session_->execute(command);
        updateStatus();
    } else if (status_ == Status::LevelCleared && command == Command::Confirm) {
        startNextLevel();
    }
}

template <typename LevelGenerator>
void Game<LevelGenerator>::updateStatus() {
    switch (session_->status()) {
        case LevelSession::Status::Running:
            break;
        case LevelSession::Status::Victory:
            log_.levelCleared(levelNumber_);
            if (generator_.hasLevel(levelNumber_ + 1)) {
                status_ = Status::LevelCleared;
            } else {
                status_ = Status::Won;
                log_.gameWon(levelNumber_);
            }
            break;
        case LevelSession::Status::Defeat:
            status_ = Status::Lost;
            log_.gameLost(levelNumber_);
            break;
    }
}

template <typename LevelGenerator>
void Game<LevelGenerator>::startNextLevel() {
    Robot player = session_->takePlayer();
    player.restoreEnergy();
    if (!difficulty_.has(Difficulty::Modifier::KeepStatusesBetweenLevels)) {
        player.clearStatuses();
    }

    ++levelNumber_;
    session_ = sessionBuilder_.build(generator_.generate(levelNumber_),
                                     std::move(player), catalog_);
    status_ = Status::Running;
    log_.levelStarted(levelNumber_, generator_.totalLevels(), difficulty_);
}
