#include "saving/SaveManager.h"

#include <cstdio>
#include <fstream>
#include <stdexcept>

void SaveManager::save(const IGame& game, const std::string& path) const {
    const GameSnapshot snapshot = capture_.capture(game);
    const std::string temporaryPath = path + ".tmp";

    {
        std::ofstream file(temporaryPath);
        if (!file.is_open()) {
            throw std::runtime_error("cannot create the file '" + temporaryPath + "'");
        }
        writer_.write(snapshot, file);
        file.flush();
        if (!file) {
            std::remove(temporaryPath.c_str());
            throw std::runtime_error("cannot write the file '" + temporaryPath + "'");
        }
    }

    std::remove(path.c_str());
    if (std::rename(temporaryPath.c_str(), path.c_str()) != 0) {
        std::remove(temporaryPath.c_str());
        throw std::runtime_error("cannot replace the file '" + path + "'");
    }
}

GameSnapshot SaveManager::load(const std::string& path) const {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("the save file '" + path + "' was not found");
    }

    GameSnapshot snapshot = reader_.read(file);
    validator_.validate(snapshot);
    return snapshot;
}
