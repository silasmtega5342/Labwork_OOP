#pragma once

#include <map>
#include <string>

#include "rendering/Color.h"
#include "rendering/Entity.h"
#include "game/LevelSession.h"

class DisplayTheme {
public:
    struct Glyph {
        char symbol;
        Color color;
    };

private:
    std::map<Entity, Glyph> defaults_;
    std::map<LevelSession::Mode, std::map<Entity, Glyph>> overrides_;

    int colorCode(Color color) const;

public:
    DisplayTheme();

    void setDefault(Entity entity, Glyph glyph);
    void setForMode(LevelSession::Mode mode, Entity entity, Glyph glyph);

    Glyph glyphFor(Entity entity, LevelSession::Mode mode) const;
    std::string render(Entity entity, LevelSession::Mode mode) const;
};
