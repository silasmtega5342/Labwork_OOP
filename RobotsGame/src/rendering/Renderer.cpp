#include "rendering/Renderer.h"

#include <iostream>

#include "rendering/FileStyle.h"
#include "rendering/StandardStyle.h"

template <typename Style>
Renderer<Style>::Renderer(const KeyBindings& bindings, const ControlNames& names,
                          const Style& style)
    : bindings_(bindings), names_(names), style_(style) {
}

template <typename Style>
std::string Renderer<Style>::keyLabel(Command command) const {
    return names_.keyName(bindings_.keyFor(command));
}

template <typename Style>
std::string Renderer<Style>::describe(Difficulty::Modifier modifier) const {
    switch (modifier) {
        case Difficulty::Modifier::SingleAbilityPerTurn:
            return "only one ability use per turn";
        case Difficulty::Modifier::RandomStatusEachTurn:
            return "a random status hits you every turn";
        case Difficulty::Modifier::KeepStatusesBetweenLevels:
            return "statuses stay with you between levels";
        case Difficulty::Modifier::NoAbilityUpgrades:
            return "no ability upgrades on rank-up";
    }
    return "";
}

template <typename Style>
void Renderer<Style>::showNotice(const std::string& text) const {
    std::cout << "\n[!] " << text << "\n";
}

template <typename Style>
void Renderer<Style>::drawMainMenu(const SelectionMenu& menu) const {
    const char* options[] = {"New game", "Load game", "Logging", "Exit"};

    std::cout << "\n=== ROBOTS ===\n";
    for (std::size_t i = 0; i < menu.size(); ++i) {
        std::cout << (i == menu.selected() ? " > " : "   ") << options[i] << '\n';
    }
    std::cout << "\nUp/Down: " << keyLabel(Command::Up) << '/'
              << keyLabel(Command::Down)
              << "   Confirm: " << keyLabel(Command::Confirm) << '\n';
}

template <typename Style>
void Renderer<Style>::drawModeChoice(const SelectionMenu& menu,
                                     int randomLevelCount) const {
    const std::string options[] = {
        "Fixed levels (read from a file)",
        "Random levels (" + std::to_string(randomLevelCount) +
            " levels, each harder than the last)",
        "Endless (until you lose)"};

    std::cout << "\n=== Choose a game mode ===\n";
    for (std::size_t i = 0; i < menu.size(); ++i) {
        std::cout << (i == menu.selected() ? " > " : "   ") << options[i] << '\n';
    }
    std::cout << "\nUp/Down: " << keyLabel(Command::Up) << '/'
              << keyLabel(Command::Down)
              << "   Confirm: " << keyLabel(Command::Confirm)
              << "   Back: " << keyLabel(Command::Cancel) << '\n';
}

template <typename Style>
void Renderer<Style>::drawDifficultyChoice(const SelectionMenu& menu) const {
    const std::string options[] = {
        "Easy   - weaker enemies, no modifiers",
        "Normal - normal enemies, 1 random modifier",
        "Hard   - stronger enemies, 2 random modifiers"};

    std::cout << "\n=== Choose the difficulty ===\n";
    for (std::size_t i = 0; i < menu.size(); ++i) {
        std::cout << (i == menu.selected() ? " > " : "   ") << options[i] << '\n';
    }
    std::cout << "\nUp/Down: " << keyLabel(Command::Up) << '/'
              << keyLabel(Command::Down)
              << "   Confirm: " << keyLabel(Command::Confirm)
              << "   Back: " << keyLabel(Command::Cancel) << '\n';
}

template <typename Style>
void Renderer<Style>::drawAbilityChoice(const SelectionMenu& menu,
                                        const AbilityCatalog& catalog) const {
    std::cout << "\n=== Pick your starting ability ===\n";
    for (std::size_t i = 0; i < catalog.size(); ++i) {
        std::cout << (i == menu.selected() ? " > " : "   ")
                  << catalog.name(i) << '\n';
    }
    std::cout << "\nUp/Down: " << keyLabel(Command::Up) << '/'
              << keyLabel(Command::Down)
              << "   Confirm: " << keyLabel(Command::Confirm)
              << "   Back: " << keyLabel(Command::Cancel) << '\n';
}

template <typename Style>
void Renderer<Style>::drawLogSettings(const SelectionMenu& menu,
                                      const LogSettings& settings) const {
    std::cout << "\n=== Logging ===\n";
    const std::vector<LogLevel> levels = logNames_.allLevels();
    for (std::size_t i = 0; i < levels.size(); ++i) {
        std::cout << (i == menu.selected() ? " > " : "   ")
                  << (settings.isEnabled(levels[i]) ? "[x] " : "[ ] ")
                  << logNames_.title(levels[i]) << '\n';
    }
    std::cout << (menu.selected() == levels.size() ? " > " : "   ") << "Back\n";
    std::cout << "\nUp/Down: " << keyLabel(Command::Up) << '/'
              << keyLabel(Command::Down)
              << "   Toggle: " << keyLabel(Command::Confirm)
              << "   Back: " << keyLabel(Command::Cancel) << '\n';
}

template <typename Style>
void Renderer<Style>::drawDifficulty(const Difficulty& difficulty) const {
    std::cout << "Difficulty: " << enumNames_.name(difficulty.level())
              << " (enemy strength " << difficulty.enemyStrengthPercent() << "%)\n";
    for (Difficulty::Modifier modifier : difficulty.modifiers()) {
        std::cout << "  modifier: " << describe(modifier) << '\n';
    }
}

template <typename Style>
void Renderer<Style>::drawGame(const IGame& game) const {
    std::cout << "\n=== LEVEL " << game.levelNumber();
    if (game.totalLevels()) {
        std::cout << " of " << *game.totalLevels();
    }
    std::cout << " ===\n";
    drawDifficulty(game.difficulty());

    drawSession(game.session());

    switch (game.status()) {
        case IGame::Status::Running:
            drawControlsHint(game.session().mode());
            break;
        case IGame::Status::LevelCleared:
            std::cout << "\nLEVEL CLEARED! Press " << keyLabel(Command::Confirm)
                      << " to continue.\n";
            break;
        case IGame::Status::Won:
            std::cout << "\nVICTORY: all levels completed!\n"
                      << "Press " << keyLabel(Command::Confirm)
                      << " to return to the menu.\n";
            break;
        case IGame::Status::Lost:
            std::cout << "\nGAME OVER: you were destroyed on level "
                      << game.levelNumber() << ".\n"
                      << "Press " << keyLabel(Command::Confirm)
                      << " to return to the menu.\n";
            break;
    }
}

template <typename Style>
void Renderer<Style>::drawSession(const LevelSession& session) const {
    std::cout << "Turn " << session.turn() << '\n';
    drawField(session);
    drawLegend(session);
    drawPlayerStats(session);
    drawModePanel(session);
    drawMessage(session.message());
}

template <typename Style>
void Renderer<Style>::drawField(const LevelSession& session) const {
    const LevelSession::Mode mode = session.mode();
    const bool showCursor = mode == LevelSession::Mode::ChoosingTarget;

    for (int y = 0; y < session.field().height(); ++y) {
        for (int x = 0; x < session.field().width(); ++x) {
            Position p{x, y};
            Entity entity = Entity::Floor;

            if (session.factoryAt(p)) {
                entity = Entity::Factory;
            } else if (!session.field().isPassable(p)) {
                entity = Entity::Wall;
            } else if (session.field().cellType(p) == Cell::Type::Slow) {
                entity = Entity::SlowCell;
            } else if (session.field().cellAt(p).hasStatuses()) {
                entity = Entity::StatusCell;
            }

            const Robot* robot = session.robotAt(p);
            if (robot != nullptr) {
                entity = robot->isEnemy() ? Entity::Enemy : Entity::Player;
            }

            if (showCursor && p == session.cursor()) {
                entity = Entity::Cursor;
            }

            std::cout << style_.render(entity, mode) << ' ';
        }
        std::cout << '\n';
    }
}

template <typename Style>
void Renderer<Style>::drawLegend(const LevelSession& session) const {
    const LevelSession::Mode mode = session.mode();

    std::cout << style_.render(Entity::Player, mode) << " you  "
              << style_.render(Entity::Enemy, mode) << " enemy  "
              << style_.render(Entity::Factory, mode) << " factory  "
              << style_.render(Entity::SlowCell, mode) << " slow  "
              << style_.render(Entity::StatusCell, mode) << " status  "
              << style_.render(Entity::Wall, mode) << " wall";
    if (mode == LevelSession::Mode::ChoosingTarget) {
        std::cout << "  " << style_.render(Entity::Cursor, mode) << " target";
    }
    std::cout << '\n';
}

template <typename Style>
void Renderer<Style>::drawPlayerStats(const LevelSession& session) const {
    const Robot& player = session.player();

    std::cout << "HP " << player.health() << '/' << player.maximumHealth()
              << "  Energy " << player.energy() << '/' << player.maximumEnergy()
              << "  Speed " << player.speed()
              << "  Rank " << player.rank()
              << "  XP " << player.experience()
              << '/' << player.experienceToRankUp() << '\n';

    std::cout << "Abilities:";
    if (player.abilities().empty()) std::cout << " none";
    for (const auto& ability : player.abilities()) {
        std::cout << "  " << ability->name() << " (lvl " << ability->level()
                  << ", cost " << ability->energyCost() << ')';
    }
    std::cout << '\n';

    std::cout << "Statuses:";
    if (player.statuses().empty()) std::cout << " none";
    for (const auto& status : player.statuses()) {
        std::cout << "  " << status->name();
    }
    std::cout << '\n';
}

template <typename Style>
void Renderer<Style>::drawModePanel(const LevelSession& session) const {
    switch (session.mode()) {
        case LevelSession::Mode::Playing:
            break;

        case LevelSession::Mode::ChoosingAbility: {
            std::cout << "\n--- Choose an ability ---\n";
            const auto& abilities = session.player().abilities();
            for (std::size_t i = 0; i < abilities.size(); ++i) {
                std::cout << (i == session.abilityMenu().selected() ? " > " : "   ")
                          << abilities[i]->name()
                          << " (cost " << abilities[i]->energyCost() << ")\n";
            }
            break;
        }

        case LevelSession::Mode::ChoosingTarget:
            std::cout << "\n--- Choose a target: cell ("
                      << session.cursor().x << ", " << session.cursor().y
                      << ") ---\n";
            break;

        case LevelSession::Mode::ChoosingRankUp: {
            std::cout << "\n=== RANK UP (rank " << session.player().rank()
                      << ") - choose a reward ===\n";
            const auto& options = session.rankUpMenu().options();
            for (std::size_t i = 0; i < options.size(); ++i) {
                std::cout << (i == session.rankUpMenu().selected() ? " > " : "   ");
                if (options[i].kind == RankUpMenu::Option::Kind::Learn) {
                    std::cout << "Learn " << options[i].abilityName << '\n';
                } else {
                    std::cout << "Upgrade " << options[i].abilityName
                              << " (lvl " << options[i].abilityLevel << ")\n";
                }
            }
            break;
        }
    }
}

template <typename Style>
void Renderer<Style>::drawMessage(LevelSession::Message message) const {
    switch (message) {
        case LevelSession::Message::None:
            return;
        case LevelSession::Message::AbilityUsed:
            std::cout << "\nAbility used.\n";
            return;
        case LevelSession::Message::NotEnoughEnergy:
            std::cout << "\nNot enough energy for this ability.\n";
            return;
        case LevelSession::Message::AbilityBlocked:
            std::cout << "\nA status blocks your abilities (Overload).\n";
            return;
        case LevelSession::Message::InvalidTarget:
            std::cout << "\nInvalid target: nothing happened.\n";
            return;
        case LevelSession::Message::AbilityLimitReached:
            std::cout << "\nOnly one ability use per turn on this difficulty.\n";
            return;
        case LevelSession::Message::NoAbilities:
            std::cout << "\nYou have no abilities.\n";
            return;
        case LevelSession::Message::MoveBlocked:
            std::cout << "\nYou cannot move there.\n";
            return;
        case LevelSession::Message::RandomStatusApplied:
            std::cout << "\nA random status was applied to you this turn.\n";
            return;
    }
}

template <typename Style>
void Renderer<Style>::drawControlsHint(LevelSession::Mode mode) const {
    const std::string directions =
        keyLabel(Command::Up) + '/' + keyLabel(Command::Left) + '/' +
        keyLabel(Command::Down) + '/' + keyLabel(Command::Right);

    std::cout << '\n';
    switch (mode) {
        case LevelSession::Mode::Playing:
            std::cout << "Move: " << directions
                      << "   Wait: " << keyLabel(Command::Wait)
                      << "   Ability: " << keyLabel(Command::UseAbility)
                      << "   Save: " << keyLabel(Command::Save)
                      << "   Load: " << keyLabel(Command::Load)
                      << "   Menu: " << keyLabel(Command::Quit) << '\n';
            break;
        case LevelSession::Mode::ChoosingAbility:
            std::cout << "Up/Down: " << keyLabel(Command::Up) << '/'
                      << keyLabel(Command::Down)
                      << "   Confirm: " << keyLabel(Command::Confirm)
                      << "   Cancel: " << keyLabel(Command::Cancel)
                      << "   Save: " << keyLabel(Command::Save) << '\n';
            break;
        case LevelSession::Mode::ChoosingTarget:
            std::cout << "Move cursor: " << directions
                      << "   Confirm: " << keyLabel(Command::Confirm)
                      << "   Cancel: " << keyLabel(Command::Cancel) << '\n';
            break;
        case LevelSession::Mode::ChoosingRankUp:
            std::cout << "Up/Down: " << keyLabel(Command::Up) << '/'
                      << keyLabel(Command::Down)
                      << "   Confirm: " << keyLabel(Command::Confirm)
                      << "   Save: " << keyLabel(Command::Save) << '\n';
            break;
    }
}

template class Renderer<StandardStyle>;
template class Renderer<FileStyle>;
