#include "game/LevelSession.h"

#include <utility>

LevelSession::LevelSession(GameState state, int enemyRank,
                           bool abilityUsedThisTurn, Start start,
                           const AbilityCatalog& catalog,
                           const Difficulty& difficulty, ILogger& logger)
    : state_(std::move(state)),
      log_(logger),
      difficulty_(difficulty),
      enemyRank_(enemyRank),
      enemyFactory_(difficulty.enemyStrengthPercent()),
      movement_(state_),
      enemyController_(state_, movement_, log_),
      factorySpawner_(state_, enemyFactory_, enemyRank, log_),
      rankUpMenu_(catalog),
      statusCatalog_(),
      random_(std::random_device{}()),
      abilityMenu_(),
      cursor_{0, 0},
      pendingAbilityIndex_(0),
      abilityUsedThisTurn_(abilityUsedThisTurn),
      mode_(Mode::Playing),
      status_(Status::Running),
      message_(Message::None) {
    if (start == Start::Fresh) {
        beginTurn();
    } else {
        offerRankUp();
    }
}

LevelSession::LevelSession(Field field, std::vector<Robot> robots,
                           std::vector<Factory> factories, int playerIndex,
                           int enemyRank, const AbilityCatalog& catalog,
                           const Difficulty& difficulty, ILogger& logger)
    : LevelSession(GameState(std::move(field), std::move(robots),
                             std::move(factories), playerIndex),
                   enemyRank, false, Start::Fresh, catalog, difficulty, logger) {
}

LevelSession::LevelSession(GameState state, int enemyRank,
                           bool abilityUsedThisTurn,
                           const AbilityCatalog& catalog,
                           const Difficulty& difficulty, ILogger& logger)
    : LevelSession(std::move(state), enemyRank, abilityUsedThisTurn,
                   Start::Resumed, catalog, difficulty, logger) {
}

void LevelSession::execute(Command command) {
    if (status_ != Status::Running) return;
    message_ = Message::None;

    const int rankBefore = state_.player().rank();

    switch (mode_) {
        case Mode::Playing:         executeInPlayingMode(command); break;
        case Mode::ChoosingAbility: executeInAbilityMenu(command); break;
        case Mode::ChoosingTarget:  executeInTargetMode(command);  break;
        case Mode::ChoosingRankUp:  executeInRankUpMenu(command);  break;
    }

    if (state_.player().rank() > rankBefore) {
        log_.rankedUp(state_.turn(), state_.player());
    }
}

Robot LevelSession::takePlayer() {
    return std::move(state_.player());
}

std::optional<Position> LevelSession::directionOf(Command command) const {
    switch (command) {
        case Command::Up:    return Position{0, -1};
        case Command::Down:  return Position{0, 1};
        case Command::Left:  return Position{-1, 0};
        case Command::Right: return Position{1, 0};
        default:             return std::nullopt;
    }
}

void LevelSession::executeInPlayingMode(Command command) {
    if (std::optional<Position> direction = directionOf(command)) {
        tryMovePlayer(direction->x, direction->y);
        return;
    }

    switch (command) {
        case Command::Wait:       wait(); break;
        case Command::UseAbility: openAbilityMenu(); break;
        default: break;
    }
}

void LevelSession::executeInAbilityMenu(Command command) {
    switch (command) {
        case Command::Up:      abilityMenu_.moveUp(); break;
        case Command::Down:    abilityMenu_.moveDown(); break;
        case Command::Cancel:  mode_ = Mode::Playing; break;
        case Command::Confirm: confirmAbilitySelection(); break;
        default: break;
    }
}

void LevelSession::executeInTargetMode(Command command) {
    if (std::optional<Position> direction = directionOf(command)) {
        moveCursor(direction->x, direction->y);
        return;
    }

    switch (command) {
        case Command::Cancel:  mode_ = Mode::Playing; break;
        case Command::Confirm: useAbility(pendingAbilityIndex_, cursor_); break;
        default: break;
    }
}

void LevelSession::executeInRankUpMenu(Command command) {
    switch (command) {
        case Command::Up:   rankUpMenu_.moveUp(); break;
        case Command::Down: rankUpMenu_.moveDown(); break;
        case Command::Confirm:
            applyRankUpReward();
            mode_ = Mode::Playing;
            break;
        default: break;
    }
}

void LevelSession::applyRankUpReward() {
    const auto& options = rankUpMenu_.options();
    if (!options.empty()) {
        const RankUpMenu::Option& option = options[rankUpMenu_.selected()];
        const std::string verb =
            option.kind == RankUpMenu::Option::Kind::Learn ? "learned " : "upgraded ";
        log_.rewardChosen(state_.turn(), verb + option.abilityName);
    }
    rankUpMenu_.applySelected(state_.player());
}

void LevelSession::tryMovePlayer(int dx, int dy) {
    const MoveResult result = movement_.tryMove(state_.playerIndex(), dx, dy);
    log_.moved(state_.turn(), state_.player(), result,
               state_.robotByIndex(result.otherIndex));

    if (result.succeeded()) {
        finishPlayerTurn();
    } else {
        message_ = Message::MoveBlocked;
    }
}

void LevelSession::wait() {
    log_.waited(state_.turn(), state_.player());
    finishPlayerTurn();
}

void LevelSession::openAbilityMenu() {
    const std::size_t count = state_.player().abilities().size();
    if (count == 0) {
        message_ = Message::NoAbilities;
        return;
    }
    abilityMenu_ = SelectionMenu(count);
    mode_ = Mode::ChoosingAbility;
}

void LevelSession::confirmAbilitySelection() {
    const std::size_t index = abilityMenu_.selected();

    if (state_.player().abilities()[index]->needsTarget()) {
        pendingAbilityIndex_ = index;
        cursor_ = Position{state_.player().x(), state_.player().y()};
        mode_ = Mode::ChoosingTarget;
    } else {
        useAbility(index, std::nullopt);
    }
}

void LevelSession::moveCursor(int dx, int dy) {
    Position next{cursor_.x + dx, cursor_.y + dy};
    if (state_.field().inBounds(next)) {
        cursor_ = next;
    } else {
        log_.cursorBlocked(state_.turn(), next);
    }
}

void LevelSession::useAbility(std::size_t index,
                              const std::optional<Position>& target) {
    mode_ = Mode::Playing;
    Robot& player = state_.player();

    if (difficulty_.has(Difficulty::Modifier::SingleAbilityPerTurn) &&
        abilityUsedThisTurn_) {
        message_ = Message::AbilityLimitReached;
        log_.abilityLimitReached(state_.turn());
        return;
    }

    const IAbility& ability = *player.abilities()[index];
    const AbilityResult result = player.useAbility(index, state_, target);

    switch (result) {
        case AbilityResult::Used:
            message_ = Message::AbilityUsed;
            abilityUsedThisTurn_ = true;
            log_.abilityUsed(state_.turn(), player, ability, target);
            break;
        case AbilityResult::NotEnoughEnergy:
            message_ = Message::NotEnoughEnergy;
            break;
        case AbilityResult::Blocked:
            message_ = Message::AbilityBlocked;
            break;
        case AbilityResult::InvalidTarget:
        case AbilityResult::UnknownAbility:
            message_ = Message::InvalidTarget;
            break;
    }

    if (result != AbilityResult::Used) {
        log_.abilityRejected(state_.turn(), player, ability, result, target);
    }

    updateStatus();
}

void LevelSession::finishPlayerTurn() {
    updateStatus();
    if (status_ != Status::Running) return;

    enemyController_.takeTurns();
    factorySpawner_.spawnEnemies();
    endOfTurn();

    updateStatus();
    if (status_ != Status::Running) return;

    state_.advanceTurn();
    beginTurn();
}

void LevelSession::beginTurn() {
    abilityUsedThisTurn_ = false;

    for (Robot& robot : state_.robots()) {
        if (robot.isAlive()) robot.onTurnStart();
    }

    offerRankUp();
}

void LevelSession::offerRankUp() {
    Robot& player = state_.player();
    if (!player.hasPendingRankUpChoice()) return;

    player.consumePendingRankUpChoice();
    const bool allowUpgrades =
        !difficulty_.has(Difficulty::Modifier::NoAbilityUpgrades);
    if (rankUpMenu_.open(player, allowUpgrades)) {
        mode_ = Mode::ChoosingRankUp;
    }
}

void LevelSession::endOfTurn() {
    for (Robot& robot : state_.robots()) {
        if (!robot.isAlive()) continue;

        robot.setEnergy(robot.energy() + 2);

        if (robot.isPlayer() &&
            difficulty_.has(Difficulty::Modifier::RandomStatusEachTurn)) {
            applyRandomStatus(robot);
        }

        robot.onTurnEnd();
    }
}

void LevelSession::applyRandomStatus(Robot& robot) {
    std::uniform_int_distribution<std::size_t> pick(0, statusCatalog_.size() - 1);
    std::unique_ptr<IStatus> status = statusCatalog_.create(pick(random_));

    log_.randomStatusApplied(state_.turn(), status->name());
    robot.applyStatus(std::move(status));
    message_ = Message::RandomStatusApplied;
}

void LevelSession::updateStatus() {
    if (state_.playerIsDead()) {
        status_ = Status::Defeat;
    } else if (state_.allEnemiesDead()) {
        status_ = Status::Victory;
    }
}
