#pragma once

#include <set>

class Difficulty {
public:
    enum class Level { Easy, Normal, Hard };

    enum class Modifier {
        SingleAbilityPerTurn,
        RandomStatusEachTurn,
        KeepStatusesBetweenLevels,
        NoAbilityUpgrades
    };

private:
    Level level_;
    std::set<Modifier> modifiers_;

public:
    Difficulty();
    Difficulty(Level level, std::set<Modifier> modifiers);

    Level level() const { return level_; }
    const std::set<Modifier>& modifiers() const { return modifiers_; }
    bool has(Modifier modifier) const;

    int enemyStrengthPercent() const;
};
