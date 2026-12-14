#include "game/GameFactory.h"

#include <stdexcept>
#include <utility>

#include "levels/FixedLevelGenerator.h"
#include "game/Game.h"
#include "levels/InfiniteLevelGenerator.h"
#include "levels/RandomLevelGenerator.h"

GameFactory::GameFactory(const AbilityCatalog& catalog, ILogger& logger,
                         const std::string& levelsFilePath)
    : catalog_(catalog),
      logger_(logger),
      levelsFilePath_(levelsFilePath),
      restorer_(catalog) {
}

std::unique_ptr<IGame> GameFactory::createNew(GameMode mode,
                                              const Difficulty& difficulty,
                                              Robot player) const {
    switch (mode) {
        case GameMode::Fixed:
            return std::make_unique<Game<FixedLevelGenerator>>(
                FixedLevelGenerator(levelsFilePath_), catalog_, difficulty, logger_,
                std::move(player));

        case GameMode::Random:
            return std::make_unique<Game<RandomLevelGenerator<kRandomLevelCount>>>(
                RandomLevelGenerator<kRandomLevelCount>(), catalog_, difficulty,
                logger_, std::move(player));

        case GameMode::Endless:
            return std::make_unique<Game<InfiniteLevelGenerator>>(
                InfiniteLevelGenerator(), catalog_, difficulty, logger_,
                std::move(player));
    }
    return nullptr;
}

std::unique_ptr<IGame> GameFactory::restore(const GameSnapshot& snapshot) const {
    const Difficulty difficulty = restorer_.restoreDifficulty(snapshot);

    switch (snapshot.mode) {
        case GameMode::Fixed: {
            FixedLevelGenerator generator(levelsFilePath_);
            if (generator.totalLevels() != snapshot.totalLevels) {
                throw std::invalid_argument(
                    "the levels file has " +
                    std::to_string(generator.totalLevels().value_or(0)) +
                    " levels, but the save was made with " +
                    std::to_string(snapshot.totalLevels));
            }
            return std::make_unique<Game<FixedLevelGenerator>>(
                std::move(generator), catalog_, difficulty, logger_,
                restorer_.restoreSession(snapshot, difficulty, logger_),
                snapshot.levelNumber);
        }

        case GameMode::Random:
            if (snapshot.totalLevels != kRandomLevelCount) {
                throw std::invalid_argument(
                    "the save has " + std::to_string(snapshot.totalLevels) +
                    " random levels, but this game uses " +
                    std::to_string(kRandomLevelCount));
            }
            return std::make_unique<Game<RandomLevelGenerator<kRandomLevelCount>>>(
                RandomLevelGenerator<kRandomLevelCount>(), catalog_, difficulty,
                logger_, restorer_.restoreSession(snapshot, difficulty, logger_),
                snapshot.levelNumber);

        case GameMode::Endless:
            return std::make_unique<Game<InfiniteLevelGenerator>>(
                InfiniteLevelGenerator(), catalog_, difficulty, logger_,
                restorer_.restoreSession(snapshot, difficulty, logger_),
                snapshot.levelNumber);
    }
    return nullptr;
}
