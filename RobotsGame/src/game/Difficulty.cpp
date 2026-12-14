#include "game/Difficulty.h"

#include <utility>

Difficulty::Difficulty() : level_(Level::Normal) {
}

Difficulty::Difficulty(Level level, std::set<Modifier> modifiers)
    : level_(level), modifiers_(std::move(modifiers)) {
}

bool Difficulty::has(Modifier modifier) const {
    return modifiers_.count(modifier) > 0;
}

int Difficulty::enemyStrengthPercent() const {
    switch (level_) {
        case Level::Easy:   return 75;
        case Level::Normal: return 100;
        case Level::Hard:   return 130;
    }
    return 100;
}
