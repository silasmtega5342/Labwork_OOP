#pragma once

#include <iosfwd>
#include <map>
#include <string>

#include "rendering/Color.h"
#include "rendering/DisplayTheme.h"
#include "rendering/Entity.h"

class ThemeLoader {
public:
    struct Result {
        DisplayTheme theme;
        std::string message;
    };

private:
    std::map<std::string, Entity> entities_;
    std::map<std::string, Color> colors_;
    std::map<std::string, LevelSession::Mode> modes_;

    std::string trim(const std::string& text) const;
    std::string toLower(const std::string& text) const;
    DisplayTheme parse(std::istream& input) const;

public:
    ThemeLoader();

    Result load(const std::string& path) const;
};
