#include "input/ConsoleKeyReader.h"

#include <cstdio>

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

#ifdef _WIN32

std::optional<char> ConsoleKeyReader::readKey() {
    int key = _getch();

    if (key == 0 || key == 224) {
        _getch();
        return '\0';
    }
    if (key == '\r') return '\n';
    return static_cast<char>(key);
}

#else

std::optional<char> ConsoleKeyReader::readKey() {
    termios original;
    const bool isTerminal = tcgetattr(STDIN_FILENO, &original) == 0;

    if (isTerminal) {
        termios raw = original;
        raw.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
        raw.c_cc[VMIN] = 1;
        raw.c_cc[VTIME] = 0;
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    }

    int key = std::getchar();

    if (isTerminal) {
        tcsetattr(STDIN_FILENO, TCSANOW, &original);
    }

    if (key == EOF) return std::nullopt;
    if (key == '\r') return '\n';
    return static_cast<char>(key);
}

#endif
