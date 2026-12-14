#include "levels/FixedLevelGenerator.h"

#include <cctype>
#include <fstream>
#include <stdexcept>

FixedLevelGenerator::FixedLevelGenerator(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("levels file '" + path + "' was not found");
    }

    const std::string prefix = "levels file '" + path + "': ";

    std::string raw;
    int lineNumber = 0;
    while (std::getline(file, raw)) {
        ++lineNumber;

        std::string line = raw;
        while (!line.empty() &&
               std::isspace(static_cast<unsigned char>(line.back()))) {
            line.pop_back();
        }
        std::string lowered;
        for (char symbol : line) {
            if (!std::isspace(static_cast<unsigned char>(symbol))) {
                lowered += static_cast<char>(
                    std::tolower(static_cast<unsigned char>(symbol)));
            }
        }

        if (lowered == "level") {
            blocks_.push_back({lineNumber, {"level"}});
        } else if (!blocks_.empty()) {
            blocks_.back().lines.push_back(line);
        } else if (!lowered.empty() && lowered[0] != '#') {
            throw std::invalid_argument(
                prefix + "line " + std::to_string(lineNumber) +
                ": text before the first 'level'");
        }
    }

    if (blocks_.empty()) {
        throw std::invalid_argument(prefix + "it contains no levels");
    }

    for (const Block& block : blocks_) {
        try {
            parser_.parse(block.lines, block.firstLine);
        } catch (const std::invalid_argument& error) {
            throw std::invalid_argument(prefix + error.what());
        }
    }
}

bool FixedLevelGenerator::hasLevel(int levelNumber) const {
    return levelNumber >= 1 &&
           levelNumber <= static_cast<int>(blocks_.size());
}

Level FixedLevelGenerator::generate(int levelNumber) {
    if (!hasLevel(levelNumber)) {
        throw std::out_of_range("there is no such level");
    }
    const Block& block = blocks_[static_cast<std::size_t>(levelNumber - 1)];
    return parser_.parse(block.lines, block.firstLine);
}

std::optional<int> FixedLevelGenerator::totalLevels() const {
    return static_cast<int>(blocks_.size());
}
