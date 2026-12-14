#pragma once

#include <optional>
#include <string>
#include <vector>

#include "entities/Cell.h"
#include "game/Difficulty.h"
#include "game/GameMode.h"
#include "entities/Robot.h"

class EnumNames {
public:
    std::string name(GameMode mode) const;
    std::optional<GameMode> parseGameMode(const std::string& text) const;

    std::string name(Difficulty::Level level) const;
    std::optional<Difficulty::Level> parseDifficultyLevel(const std::string& text) const;

    std::vector<Difficulty::Modifier> allModifiers() const;
    std::string name(Difficulty::Modifier modifier) const;
    std::optional<Difficulty::Modifier> parseModifier(const std::string& text) const;

    std::string name(Robot::Faction faction) const;
    std::optional<Robot::Faction> parseFaction(const std::string& text) const;

    std::string name(Cell::Type type) const;
    std::optional<Cell::Type> parseCellType(const std::string& text) const;
};
