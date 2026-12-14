#include "app/Application.h"

#include <exception>
#include <utility>

#include "saving/EnumNames.h"
#include "rendering/FileStyle.h"
#include "input/KeyBindingsLoader.h"
#include "logging/SingleFileOutput.h"
#include "logging/SplitFileOutput.h"
#include "rendering/StandardStyle.h"

template <typename Style, typename Output>
Application<Style, Output>::Application(const ApplicationFiles& files)
    : files_(files),
      controlNames_(),
      bindings_(),
      keyReader_(),
      input_(keyReader_, bindings_),
      style_(files.style),
      renderer_(bindings_, controlNames_, style_),
      catalog_(),
      logger_(),
      logSettingsStorage_(),
      logLevelNames_(),
      playerFactory_(),
      gameFactory_(catalog_, logger_, files.levels),
      saveManager_(),
      difficultyBuilder_(),
      menu_(),
      game_(),
      mode_(GameMode::Fixed),
      difficultyLevel_(Difficulty::Level::Normal),
      state_(State::MainMenu),
      startupNotices_() {
    LogSettingsStorage::Result logSettings = logSettingsStorage_.load(files.logging);
    logger_.setSettings(logSettings.settings);

    KeyBindingsLoader::Result controls = KeyBindingsLoader().load(files.controls);
    bindings_ = controls.bindings;

    for (const std::string& notice :
         {logSettings.message, controls.message, style_.notice()}) {
        if (!notice.empty()) startupNotices_.push_back(notice);
    }

    openMainMenu();
}

template <typename Style, typename Output>
void Application<Style, Output>::run() {
    logger_.log(LogLevel::ProgramInfo, "Application started");

    for (const std::string& notice : startupNotices_) {
        reportError(notice);
    }

    while (state_ != State::Exited) {
        draw();
        handle(input_.readCommand());
    }

    logger_.log(LogLevel::ProgramInfo, "Application closed");
}

template <typename Style, typename Output>
void Application<Style, Output>::reportError(const std::string& text) {
    logger_.log(LogLevel::ProgramError, text);
    renderer_.showNotice(text);
}

template <typename Style, typename Output>
void Application<Style, Output>::draw() const {
    switch (state_) {
        case State::MainMenu:
            renderer_.drawMainMenu(menu_);
            break;
        case State::ChoosingMode:
            renderer_.drawModeChoice(menu_, gameFactory_.randomLevelCount());
            break;
        case State::ChoosingDifficulty:
            renderer_.drawDifficultyChoice(menu_);
            break;
        case State::ChoosingStartingAbility:
            renderer_.drawAbilityChoice(menu_, catalog_);
            break;
        case State::LogSettingsMenu:
            renderer_.drawLogSettings(menu_, logger_.settings());
            break;
        case State::Playing:
        case State::GameOver:
            renderer_.drawGame(*game_);
            break;
        case State::Exited:
            break;
    }
}

template <typename Style, typename Output>
void Application<Style, Output>::handle(Command command) {
    switch (state_) {
        case State::MainMenu:                handleMainMenu(command); break;
        case State::ChoosingMode:            handleModeChoice(command); break;
        case State::ChoosingDifficulty:      handleDifficultyChoice(command); break;
        case State::ChoosingStartingAbility: handleAbilityChoice(command); break;
        case State::LogSettingsMenu:         handleLogSettings(command); break;
        case State::Playing:                 handlePlaying(command); break;
        case State::GameOver:                handleGameOver(command); break;
        case State::Exited:                  break;
    }
}

template <typename Style, typename Output>
void Application<Style, Output>::handleMainMenu(Command command) {
    switch (command) {
        case Command::Up:   menu_.moveUp(); break;
        case Command::Down: menu_.moveDown(); break;
        case Command::Quit: state_ = State::Exited; break;
        case Command::Confirm:
            switch (menu_.selected()) {
                case 0:  openModeChoice(); break;
                case 1:  loadGame(); break;
                case 2:  openLogSettings(); break;
                default: state_ = State::Exited; break;
            }
            break;
        default: break;
    }
}

template <typename Style, typename Output>
void Application<Style, Output>::handleModeChoice(Command command) {
    switch (command) {
        case Command::Up:      menu_.moveUp(); break;
        case Command::Down:    menu_.moveDown(); break;
        case Command::Cancel:
        case Command::Quit:    openMainMenu(); break;
        case Command::Confirm:
            switch (menu_.selected()) {
                case 0:  mode_ = GameMode::Fixed; break;
                case 1:  mode_ = GameMode::Random; break;
                default: mode_ = GameMode::Endless; break;
            }
            openDifficultyChoice();
            break;
        default: break;
    }
}

template <typename Style, typename Output>
void Application<Style, Output>::handleDifficultyChoice(Command command) {
    switch (command) {
        case Command::Up:      menu_.moveUp(); break;
        case Command::Down:    menu_.moveDown(); break;
        case Command::Cancel:  openModeChoice(); break;
        case Command::Quit:    openMainMenu(); break;
        case Command::Confirm:
            switch (menu_.selected()) {
                case 0:  difficultyLevel_ = Difficulty::Level::Easy; break;
                case 1:  difficultyLevel_ = Difficulty::Level::Normal; break;
                default: difficultyLevel_ = Difficulty::Level::Hard; break;
            }
            openAbilityChoice();
            break;
        default: break;
    }
}

template <typename Style, typename Output>
void Application<Style, Output>::handleAbilityChoice(Command command) {
    switch (command) {
        case Command::Up:      menu_.moveUp(); break;
        case Command::Down:    menu_.moveDown(); break;
        case Command::Cancel:  openDifficultyChoice(); break;
        case Command::Quit:    openMainMenu(); break;
        case Command::Confirm: startNewGame(menu_.selected()); break;
        default: break;
    }
}

template <typename Style, typename Output>
void Application<Style, Output>::handleLogSettings(Command command) {
    const std::size_t backIndex = logLevelNames_.allLevels().size();

    switch (command) {
        case Command::Up:      menu_.moveUp(); break;
        case Command::Down:    menu_.moveDown(); break;
        case Command::Cancel:
        case Command::Quit:    openMainMenu(); break;
        case Command::Confirm:
            if (menu_.selected() == backIndex) {
                openMainMenu();
            } else {
                toggleLogLevel(menu_.selected());
            }
            break;
        default: break;
    }
}

template <typename Style, typename Output>
void Application<Style, Output>::handlePlaying(Command command) {
    switch (command) {
        case Command::Quit:
            leaveGame();
            return;
        case Command::Save:
            saveGame();
            return;
        case Command::Load:
            loadGame();
            return;
        default:
            break;
    }

    game_->execute(command);

    if (game_->status() == IGame::Status::Won ||
        game_->status() == IGame::Status::Lost) {
        state_ = State::GameOver;
    }
}

template <typename Style, typename Output>
void Application<Style, Output>::handleGameOver(Command command) {
    if (command == Command::Confirm || command == Command::Quit) {
        leaveGame();
    }
}

template <typename Style, typename Output>
void Application<Style, Output>::openMainMenu() {
    menu_ = SelectionMenu(4);
    state_ = State::MainMenu;
}

template <typename Style, typename Output>
void Application<Style, Output>::openModeChoice() {
    menu_ = SelectionMenu(3);
    state_ = State::ChoosingMode;
}

template <typename Style, typename Output>
void Application<Style, Output>::openDifficultyChoice() {
    menu_ = SelectionMenu(3);
    state_ = State::ChoosingDifficulty;
}

template <typename Style, typename Output>
void Application<Style, Output>::openAbilityChoice() {
    menu_ = SelectionMenu(catalog_.size());
    state_ = State::ChoosingStartingAbility;
}

template <typename Style, typename Output>
void Application<Style, Output>::openLogSettings() {
    menu_ = SelectionMenu(logLevelNames_.allLevels().size() + 1);
    state_ = State::LogSettingsMenu;
}

template <typename Style, typename Output>
void Application<Style, Output>::startNewGame(std::size_t startingAbilityIndex) {
    const EnumNames names;
    const Difficulty difficulty = difficultyBuilder_.build(difficultyLevel_);

    try {
        Robot player =
            playerFactory_.createPlayer(catalog_.create(startingAbilityIndex));
        game_ = gameFactory_.createNew(mode_, difficulty, std::move(player));
        state_ = State::Playing;

        logger_.log(LogLevel::ProgramInfo,
                    "New game started: mode " + names.name(mode_) + ", difficulty " +
                        names.name(difficulty.level()));
    } catch (const std::exception& error) {
        game_.reset();
        reportError(std::string("Cannot start the game: ") + error.what());
        openMainMenu();
    }
}

template <typename Style, typename Output>
void Application<Style, Output>::leaveGame() {
    game_.reset();
    logger_.log(LogLevel::ProgramInfo, "Returned to the main menu");
    openMainMenu();
}

template <typename Style, typename Output>
void Application<Style, Output>::saveGame() {
    logger_.log(LogLevel::ProgramInfo, "Attempt to save the game to " + files_.save);

    if (game_->status() != IGame::Status::Running) {
        reportError("The game cannot be saved right now.");
        return;
    }

    try {
        saveManager_.save(*game_, files_.save);
        logger_.log(LogLevel::ProgramInfo, "Game saved to " + files_.save);
        renderer_.showNotice("Game saved.");
    } catch (const std::exception& error) {
        reportError(std::string("Cannot save the game: ") + error.what());
    }
}

template <typename Style, typename Output>
void Application<Style, Output>::loadGame() {
    logger_.log(LogLevel::ProgramInfo, "Attempt to load the game from " + files_.save);

    try {
        const GameSnapshot snapshot = saveManager_.load(files_.save);
        std::unique_ptr<IGame> restored = gameFactory_.restore(snapshot);

        game_ = std::move(restored);
        state_ = State::Playing;

        logger_.log(LogLevel::ProgramInfo, "Game loaded from " + files_.save);
        renderer_.showNotice("Game loaded.");
    } catch (const std::exception& error) {
        reportError(std::string("Cannot load the game: ") + error.what());
    }
}

template <typename Style, typename Output>
void Application<Style, Output>::toggleLogLevel(std::size_t index) {
    const LogLevel level = logLevelNames_.allLevels()[index];

    LogSettings settings = logger_.settings();
    settings.toggle(level);
    logger_.setSettings(settings);

    logger_.log(LogLevel::ProgramInfo,
                "Logging of '" + logLevelNames_.title(level) + "' is now " +
                    (settings.isEnabled(level) ? "on" : "off"));

    try {
        logSettingsStorage_.save(settings, files_.logging);
    } catch (const std::exception& error) {
        reportError(error.what());
    }
}

template class Application<StandardStyle, SingleFileOutput>;
template class Application<StandardStyle, SplitFileOutput>;
template class Application<FileStyle, SingleFileOutput>;
template class Application<FileStyle, SplitFileOutput>;
