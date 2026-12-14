#include "rendering/DisplayTheme.h"

DisplayTheme::DisplayTheme()
    : defaults_{{Entity::Player, {'@', Color::None}},
                {Entity::Enemy, {'E', Color::None}},
                {Entity::Factory, {'F', Color::None}},
                {Entity::Wall, {'#', Color::None}},
                {Entity::SlowCell, {'~', Color::None}},
                {Entity::StatusCell, {'*', Color::None}},
                {Entity::Floor, {'.', Color::None}},
                {Entity::Cursor, {'X', Color::None}}} {
}

void DisplayTheme::setDefault(Entity entity, Glyph glyph) {
    defaults_[entity] = glyph;
}

void DisplayTheme::setForMode(LevelSession::Mode mode, Entity entity, Glyph glyph) {
    overrides_[mode][entity] = glyph;
}

DisplayTheme::Glyph DisplayTheme::glyphFor(Entity entity,
                                           LevelSession::Mode mode) const {
    auto modeEntry = overrides_.find(mode);
    if (modeEntry != overrides_.end()) {
        auto glyph = modeEntry->second.find(entity);
        if (glyph != modeEntry->second.end()) return glyph->second;
    }
    return defaults_.at(entity);
}

int DisplayTheme::colorCode(Color color) const {
    switch (color) {
        case Color::None:          return 0;
        case Color::Black:         return 30;
        case Color::Red:           return 31;
        case Color::Green:         return 32;
        case Color::Yellow:        return 33;
        case Color::Blue:          return 34;
        case Color::Magenta:       return 35;
        case Color::Cyan:          return 36;
        case Color::White:         return 37;
        case Color::BrightBlack:   return 90;
        case Color::BrightRed:     return 91;
        case Color::BrightGreen:   return 92;
        case Color::BrightYellow:  return 93;
        case Color::BrightBlue:    return 94;
        case Color::BrightMagenta: return 95;
        case Color::BrightCyan:    return 96;
        case Color::BrightWhite:   return 97;
    }
    return 0;
}

std::string DisplayTheme::render(Entity entity, LevelSession::Mode mode) const {
    const Glyph glyph = glyphFor(entity, mode);
    if (glyph.color == Color::None) return std::string(1, glyph.symbol);

    return "\033[" + std::to_string(colorCode(glyph.color)) + "m" +
           std::string(1, glyph.symbol) + "\033[0m";
}
