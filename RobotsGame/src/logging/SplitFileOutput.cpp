#include "logging/SplitFileOutput.h"

#include <fstream>
#include <utility>

SplitFileOutput::SplitFileOutput(std::string infoPath, std::string errorPath)
    : infoPath_(std::move(infoPath)), errorPath_(std::move(errorPath)) {
}

void SplitFileOutput::write(LogLevel level, const std::string& line) {
    const std::string& path = names_.isError(level) ? errorPath_ : infoPath_;

    std::ofstream file(path, std::ios::app);
    if (file.is_open()) {
        file << line << '\n';
    }
}
