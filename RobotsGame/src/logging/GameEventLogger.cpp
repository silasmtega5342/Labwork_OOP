#include "logging/GameEventLogger.h"

GameEventLogger::GameEventLogger(ILogger& logger) : logger_(logger) {
}

std::string GameEventLogger::at(Position p) const {
    return "(" + std::to_string(p.x) + ", " + std::to_string(p.y) + ")";
}

std::string GameEventLogger::located(const Robot& robot) const {
    return robot.description() + " at " + at(Position{robot.x(), robot.y()});
}

std::string GameEventLogger::prefix(int turn) const {
    return "[turn " + std::to_string(turn) + "] ";
}

void GameEventLogger::moved(int turn, const Robot& actor,
                            const MoveResult& result, const Robot* other) {
    if (result.succeeded()) {
        std::string text = prefix(turn) + actor.description() + " moved from " +
                           at(result.from) + " to " + at(result.to);
        if (result.outcome == MoveResult::Outcome::Interacted && other != nullptr) {
            text += " and " + result.interaction + " " + located(*other);
        }
        logger_.log(LogLevel::GameInfo, text);
        return;
    }

    if (!actor.isPlayer() || result.outcome == MoveResult::Outcome::NoDirection) {
        return;
    }

    std::string reason;
    switch (result.outcome) {
        case MoveResult::Outcome::OutOfBounds:
            reason = "the move would leave the field";
            break;
        case MoveResult::Outcome::Wall:
            reason = "a wall is in the way";
            break;
        case MoveResult::Outcome::Factory:
            reason = "a factory is in the way";
            break;
        case MoveResult::Outcome::TooSlow:
            reason = "not enough speed to enter the next cell";
            break;
        case MoveResult::Outcome::Immobilized:
            reason = "a status blocks movement";
            break;
        default:
            reason = "the move is not possible";
            break;
    }
    logger_.log(LogLevel::GameError,
                prefix(turn) + actor.description() + " could not move from " +
                    at(result.from) + ": " + reason);
}

void GameEventLogger::waited(int turn, const Robot& actor) {
    logger_.log(LogLevel::GameInfo,
                prefix(turn) + actor.description() + " waits at " +
                    at(Position{actor.x(), actor.y()}));
}

void GameEventLogger::abilityUsed(int turn, const Robot& actor,
                                  const IAbility& ability,
                                  const std::optional<Position>& target) {
    std::string text = prefix(turn) + actor.description() + " used " + ability.name() +
                       " (level " + std::to_string(ability.level()) + ")";
    if (target) text += " targeting " + at(*target);
    logger_.log(LogLevel::GameInfo, text);
}

void GameEventLogger::abilityRejected(int turn, const Robot& actor,
                                      const IAbility& ability,
                                      AbilityResult result,
                                      const std::optional<Position>& target) {
    std::string reason;
    switch (result) {
        case AbilityResult::NotEnoughEnergy:
            reason = "not enough energy";
            break;
        case AbilityResult::Blocked:
            reason = "a status blocks abilities";
            break;
        case AbilityResult::InvalidTarget:
            reason = "invalid target";
            if (target) reason += " " + at(*target);
            break;
        case AbilityResult::UnknownAbility:
            reason = "no such ability";
            break;
        case AbilityResult::Used:
            return;
    }
    logger_.log(LogLevel::GameError,
                prefix(turn) + actor.description() + " could not use " +
                    ability.name() + ": " + reason);
}

void GameEventLogger::abilityLimitReached(int turn) {
    logger_.log(LogLevel::GameError,
                prefix(turn) + "player tried to use a second ability in one turn");
}

void GameEventLogger::cursorBlocked(int turn, Position attempted) {
    logger_.log(LogLevel::GameError,
                prefix(turn) + "target cursor cannot move to " + at(attempted) +
                    ": outside the field");
}

void GameEventLogger::rankedUp(int turn, const Robot& robot) {
    logger_.log(LogLevel::GameInfo,
                prefix(turn) + robot.description() + " reached a new rank");
}

void GameEventLogger::rewardChosen(int turn, const std::string& reward) {
    logger_.log(LogLevel::GameInfo, prefix(turn) + "player chose: " + reward);
}

void GameEventLogger::randomStatusApplied(int turn, const std::string& statusName) {
    logger_.log(LogLevel::GameInfo,
                prefix(turn) + "random status applied to the player: " + statusName);
}

void GameEventLogger::spawned(int turn, Position factory, Position spawnAt, int rank) {
    logger_.log(LogLevel::GameInfo,
                prefix(turn) + "factory at " + at(factory) + " produced an enemy (rank " +
                    std::to_string(rank) + ") at " + at(spawnAt));
}

void GameEventLogger::levelStarted(int number, const std::optional<int>& total,
                                   const Difficulty& difficulty) {
    std::string text = "Level " + std::to_string(number);
    if (total) text += " of " + std::to_string(*total);
    text += " started. Difficulty: " + names_.name(difficulty.level());
    for (Difficulty::Modifier modifier : difficulty.modifiers()) {
        text += ", " + names_.name(modifier);
    }
    logger_.log(LogLevel::GameInfo, text);
}

void GameEventLogger::levelCleared(int number) {
    logger_.log(LogLevel::GameInfo,
                "Level " + std::to_string(number) + " cleared");
}

void GameEventLogger::gameWon(int number) {
    logger_.log(LogLevel::GameInfo,
                "Game won: level " + std::to_string(number) + " was the last one");
}

void GameEventLogger::gameLost(int number) {
    logger_.log(LogLevel::GameInfo,
                "Game lost on level " + std::to_string(number));
}

void GameEventLogger::gameRestored(int number, int turn) {
    logger_.log(LogLevel::GameInfo,
                "Game restored: level " + std::to_string(number) + ", turn " +
                    std::to_string(turn));
}
