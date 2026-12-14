#pragma once

#include <string>

#include "abilities/AbilityCatalog.h"
#include "input/Command.h"
#include "input/ControlNames.h"
#include "game/Difficulty.h"
#include "saving/EnumNames.h"
#include "game/IGame.h"
#include "input/KeyBindings.h"
#include "game/LevelSession.h"
#include "logging/LogLevelNames.h"
#include "logging/LogSettings.h"
#include "input/SelectionMenu.h"

template <typename Style>
class Renderer {
private:
    const KeyBindings& bindings_;
    const ControlNames& names_;
    const Style& style_;
    EnumNames enumNames_;
    LogLevelNames logNames_;

    std::string keyLabel(Command command) const;
    std::string describe(Difficulty::Modifier modifier) const;

    void drawSession(const LevelSession& session) const;
    void drawField(const LevelSession& session) const;
    void drawLegend(const LevelSession& session) const;
    void drawPlayerStats(const LevelSession& session) const;
    void drawModePanel(const LevelSession& session) const;
    void drawMessage(LevelSession::Message message) const;
    void drawControlsHint(LevelSession::Mode mode) const;
    void drawDifficulty(const Difficulty& difficulty) const;

public:
    Renderer(const KeyBindings& bindings, const ControlNames& names,
             const Style& style);

    void showNotice(const std::string& text) const;
    void drawMainMenu(const SelectionMenu& menu) const;
    void drawModeChoice(const SelectionMenu& menu, int randomLevelCount) const;
    void drawDifficultyChoice(const SelectionMenu& menu) const;
    void drawAbilityChoice(const SelectionMenu& menu,
                           const AbilityCatalog& catalog) const;
    void drawLogSettings(const SelectionMenu& menu,
                         const LogSettings& settings) const;
    void drawGame(const IGame& game) const;
};
