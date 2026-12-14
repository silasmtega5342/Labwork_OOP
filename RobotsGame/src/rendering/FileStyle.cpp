#include "rendering/FileStyle.h"
#include "rendering/ThemeLoader.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

FileStyle::FileStyle(const std::string& path) {
#ifdef _WIN32
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD consoleMode = 0;
    if (output != INVALID_HANDLE_VALUE && GetConsoleMode(output, &consoleMode)) {
        SetConsoleMode(output, consoleMode | 0x0004);
    }
#endif

    ThemeLoader::Result loaded = ThemeLoader().load(path);
    theme_ = loaded.theme;
    notice_ = loaded.message;
}

std::string FileStyle::render(Entity entity, LevelSession::Mode mode) const {
    return theme_.render(entity, mode);
}