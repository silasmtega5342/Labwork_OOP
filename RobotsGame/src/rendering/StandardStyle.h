#pragma once

#include <string>

#include "rendering/DisplayTheme.h"
#include "rendering/Entity.h"
#include "game/LevelSession.h"

class StandardStyle {
private:
    DisplayTheme theme_;
    std::string notice_;

public:
    explicit StandardStyle(const std::string& path);

    std::string render(Entity entity, LevelSession::Mode mode) const;
    const std::string& notice() const { return notice_; }
};
