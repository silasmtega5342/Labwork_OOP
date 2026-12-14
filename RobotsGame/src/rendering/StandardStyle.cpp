#include "rendering/StandardStyle.h"

StandardStyle::StandardStyle(const std::string&) : theme_(), notice_() {
}

std::string StandardStyle::render(Entity entity, LevelSession::Mode mode) const {
    return theme_.render(entity, mode);
}
