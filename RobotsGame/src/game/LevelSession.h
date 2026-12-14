#pragma once

#include <cstddef>
#include <optional>
#include <random>
#include <vector>

#include "abilities/AbilityCatalog.h"
#include "input/Command.h"
#include "game/Difficulty.h"
#include "game/EnemyController.h"
#include "game/EnemyFactory.h"
#include "entities/Factory.h"
#include "game/FactorySpawner.h"
#include "entities/Field.h"
#include "logging/GameEventLogger.h"
#include "game/GameState.h"
#include "logging/ILogger.h"
#include "game/MovementSystem.h"
#include "entities/Position.h"
#include "game/RankUpMenu.h"
#include "entities/Robot.h"
#include "input/SelectionMenu.h"
#include "statuses/StatusCatalog.h"

class LevelSession {
public:
    enum class Status { Running, Victory, Defeat };

    enum class Mode { Playing, ChoosingAbility, ChoosingTarget, ChoosingRankUp };

    enum class Message {
        None,
        AbilityUsed,
        NotEnoughEnergy,
        AbilityBlocked,
        InvalidTarget,
        AbilityLimitReached,
        NoAbilities,
        MoveBlocked,
        RandomStatusApplied
    };

private:
    enum class Start { Fresh, Resumed };

    GameState state_;
    GameEventLogger log_;
    Difficulty difficulty_;
    int enemyRank_;
    EnemyFactory enemyFactory_;
    MovementSystem movement_;
    EnemyController enemyController_;
    FactorySpawner factorySpawner_;
    RankUpMenu rankUpMenu_;
    StatusCatalog statusCatalog_;
    std::mt19937 random_;
    SelectionMenu abilityMenu_;
    Position cursor_;
    std::size_t pendingAbilityIndex_;
    bool abilityUsedThisTurn_;
    Mode mode_;
    Status status_;
    Message message_;

    LevelSession(GameState state, int enemyRank, bool abilityUsedThisTurn,
                 Start start, const AbilityCatalog& catalog,
                 const Difficulty& difficulty, ILogger& logger);

public:
    LevelSession(Field field, std::vector<Robot> robots,
                 std::vector<Factory> factories, int playerIndex,
                 int enemyRank, const AbilityCatalog& catalog,
                 const Difficulty& difficulty, ILogger& logger);

    LevelSession(GameState state, int enemyRank, bool abilityUsedThisTurn,
                 const AbilityCatalog& catalog, const Difficulty& difficulty,
                 ILogger& logger);

    LevelSession(const LevelSession&) = delete;
    LevelSession& operator=(const LevelSession&) = delete;

    void execute(Command command);

    Robot takePlayer();

    Status status() const { return status_; }
    Mode mode() const { return mode_; }
    Message message() const { return message_; }

    const SelectionMenu& abilityMenu() const { return abilityMenu_; }
    const RankUpMenu& rankUpMenu() const { return rankUpMenu_; }
    Position cursor() const { return cursor_; }

    int enemyRank() const { return enemyRank_; }
    bool abilityUsedThisTurn() const { return abilityUsedThisTurn_; }
    const Difficulty& difficulty() const { return difficulty_; }

    const Field& field() const { return state_.field(); }
    const std::vector<Robot>& robots() const { return state_.robots(); }
    const std::vector<Factory>& factories() const { return state_.factories(); }
    const Robot& player() const { return state_.player(); }
    int playerIndex() const { return state_.playerIndex(); }
    int turn() const { return state_.turn(); }

    const Robot* robotAt(Position p) const { return state_.robotAt(p); }
    bool factoryAt(Position p) const { return state_.factoryAt(p); }

private:
    void executeInPlayingMode(Command command);
    void executeInAbilityMenu(Command command);
    void executeInTargetMode(Command command);
    void executeInRankUpMenu(Command command);

    std::optional<Position> directionOf(Command command) const;

    void tryMovePlayer(int dx, int dy);
    void wait();
    void openAbilityMenu();
    void confirmAbilitySelection();
    void moveCursor(int dx, int dy);
    void useAbility(std::size_t index, const std::optional<Position>& target);
    void applyRankUpReward();

    void finishPlayerTurn();
    void beginTurn();
    void offerRankUp();
    void endOfTurn();
    void applyRandomStatus(Robot& robot);
    void updateStatus();
};
