#pragma once

#include <optional>
#include <string>
#include <vector>

#include "game/GameMode.h"
#include "levels/Level.h"
#include "levels/LevelParser.h"

class FixedLevelGenerator {
private:
    struct Block {
        int firstLine;
        std::vector<std::string> lines;
    };

    LevelParser parser_;
    std::vector<Block> blocks_;

public:
    explicit FixedLevelGenerator(const std::string& path);

    bool hasLevel(int levelNumber) const;
    Level generate(int levelNumber);
    std::optional<int> totalLevels() const;
    GameMode mode() const { return GameMode::Fixed; }
};
