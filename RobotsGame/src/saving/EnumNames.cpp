#include "saving/EnumNames.h"

std::string EnumNames::name(GameMode mode) const {
    switch (mode) {
        case GameMode::Fixed:   return "Fixed";
        case GameMode::Random:  return "Random";
        case GameMode::Endless: return "Endless";
    }
    return "";
}

std::optional<GameMode> EnumNames::parseGameMode(const std::string& text) const {
    for (GameMode mode : {GameMode::Fixed, GameMode::Random, GameMode::Endless}) {
        if (name(mode) == text) return mode;
    }
    return std::nullopt;
}

std::string EnumNames::name(Difficulty::Level level) const {
    switch (level) {
        case Difficulty::Level::Easy:   return "Easy";
        case Difficulty::Level::Normal: return "Normal";
        case Difficulty::Level::Hard:   return "Hard";
    }
    return "";
}

std::optional<Difficulty::Level> EnumNames::parseDifficultyLevel(
        const std::string& text) const {
    for (Difficulty::Level level : {Difficulty::Level::Easy,
                                    Difficulty::Level::Normal,
                                    Difficulty::Level::Hard}) {
        if (name(level) == text) return level;
    }
    return std::nullopt;
}

std::vector<Difficulty::Modifier> EnumNames::allModifiers() const {
    return {Difficulty::Modifier::SingleAbilityPerTurn,
            Difficulty::Modifier::RandomStatusEachTurn,
            Difficulty::Modifier::KeepStatusesBetweenLevels,
            Difficulty::Modifier::NoAbilityUpgrades};
}

std::string EnumNames::name(Difficulty::Modifier modifier) const {
    switch (modifier) {
        case Difficulty::Modifier::SingleAbilityPerTurn:      return "SingleAbilityPerTurn";
        case Difficulty::Modifier::RandomStatusEachTurn:      return "RandomStatusEachTurn";
        case Difficulty::Modifier::KeepStatusesBetweenLevels: return "KeepStatusesBetweenLevels";
        case Difficulty::Modifier::NoAbilityUpgrades:         return "NoAbilityUpgrades";
    }
    return "";
}

std::optional<Difficulty::Modifier> EnumNames::parseModifier(
        const std::string& text) const {
    for (Difficulty::Modifier modifier : allModifiers()) {
        if (name(modifier) == text) return modifier;
    }
    return std::nullopt;
}

std::string EnumNames::name(Robot::Faction faction) const {
    switch (faction) {
        case Robot::Faction::Player: return "Player";
        case Robot::Faction::Ally:   return "Ally";
        case Robot::Faction::Enemy:  return "Enemy";
    }
    return "";
}

std::optional<Robot::Faction> EnumNames::parseFaction(const std::string& text) const {
    for (Robot::Faction faction : {Robot::Faction::Player, Robot::Faction::Ally,
                                   Robot::Faction::Enemy}) {
        if (name(faction) == text) return faction;
    }
    return std::nullopt;
}

std::string EnumNames::name(Cell::Type type) const {
    switch (type) {
        case Cell::Type::Floor: return "Floor";
        case Cell::Type::Slow:  return "Slow";
        case Cell::Type::Wall:  return "Wall";
    }
    return "";
}

std::optional<Cell::Type> EnumNames::parseCellType(const std::string& text) const {
    for (Cell::Type type : {Cell::Type::Floor, Cell::Type::Slow, Cell::Type::Wall}) {
        if (name(type) == text) return type;
    }
    return std::nullopt;
}
