#pragma once

#include <memory>
#include <string>
#include <vector>

#include "abilities/AbilityCatalog.h"
#include "app/ApplicationFiles.h"
#include "input/Command.h"
#include "input/ConsoleKeyReader.h"
#include "input/ControlNames.h"
#include "game/Difficulty.h"
#include "game/DifficultyBuilder.h"
#include "game/GameFactory.h"
#include "game/GameMode.h"
#include "game/IGame.h"
#include "input/InputHandler.h"
#include "input/KeyBindings.h"
#include "logging/LogLevelNames.h"
#include "logging/LogSettingsStorage.h"
#include "logging/Logger.h"
#include "game/PlayerFactory.h"
#include "rendering/Renderer.h"
#include "saving/SaveManager.h"
#include "input/SelectionMenu.h"

template <typename Style, typename Output>
class Application {
private:
    enum class State {
        MainMenu,
        ChoosingMode,
        ChoosingDifficulty,
        ChoosingStartingAbility,
        LogSettingsMenu,
        Playing,
        GameOver,
        Exited
    };

    ApplicationFiles files_;
    ControlNames controlNames_;
    KeyBindings bindings_;
    ConsoleKeyReader keyReader_;
    InputHandler input_;
    Style style_;
    Renderer<Style> renderer_;
    AbilityCatalog catalog_;
    Logger<Output> logger_;
    LogSettingsStorage logSettingsStorage_;
    LogLevelNames logLevelNames_;
    PlayerFactory playerFactory_;
    GameFactory gameFactory_;
    SaveManager saveManager_;
    DifficultyBuilder difficultyBuilder_;
    SelectionMenu menu_;
    std::unique_ptr<IGame> game_;
    GameMode mode_;
    Difficulty::Level difficultyLevel_;
    State state_;
    std::vector<std::string> startupNotices_;

public:
    explicit Application(const ApplicationFiles& files = ApplicationFiles());

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    void run();

private:
    void draw() const;
    void handle(Command command);

    void handleMainMenu(Command command);
    void handleModeChoice(Command command);
    void handleDifficultyChoice(Command command);
    void handleAbilityChoice(Command command);
    void handleLogSettings(Command command);
    void handlePlaying(Command command);
    void handleGameOver(Command command);

    void openMainMenu();
    void openModeChoice();
    void openDifficultyChoice();
    void openAbilityChoice();
    void openLogSettings();

    void startNewGame(std::size_t startingAbilityIndex);
    void leaveGame();
    void saveGame();
    void loadGame();
    void toggleLogLevel(std::size_t index);

    void reportError(const std::string& text);
};
