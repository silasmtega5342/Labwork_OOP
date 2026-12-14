#pragma once

#include <string>
#include <vector>

#include "levels/Level.h"
#include "statuses/StatusCatalog.h"

class LevelParser {
private:
    StatusCatalog statuses_;

    struct StatusLine {
        int x;
        int y;
        std::string name;
        int lineNumber;
    };

    std::string trim(const std::string& text) const;
    std::string toLower(const std::string& text) const;

public:
    Level parse(const std::vector<std::string>& lines, int firstLineNumber) const;
};
