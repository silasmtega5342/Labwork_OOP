#include "logging/SingleFileOutput.h"

#include <fstream>
#include <utility>

SingleFileOutput::SingleFileOutput(std::string path) : path_(std::move(path)) {
}

void SingleFileOutput::write(LogLevel, const std::string& line) {
    std::ofstream file(path_, std::ios::app);
    if (file.is_open()) {
        file << line << '\n';
    }
}
