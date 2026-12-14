#pragma once

#include <string>
#include <vector>

#include "entities/Cell.h"
#include "game/Difficulty.h"
#include "game/GameMode.h"
#include "entities/Robot.h"

struct GameSnapshot {
    struct StatusData {
        std::string name;
        std::vector<int> parameters;
    };

    struct CellData {
        Cell::Type type = Cell::Type::Floor;
        std::vector<StatusData> statuses;
    };

    struct FactoryData {
        int x = 0;
        int y = 0;
        int interval = 1;
        int turnsSinceSpawn = 0;
    };

    struct AbilityData {
        std::string name;
        int level = 0;
    };

    struct RobotData {
        Robot::Faction faction = Robot::Faction::Enemy;
        int health = 0;
        int maxHealth = 0;
        int attack = 0;
        int energy = 0;
        int maxEnergy = 0;
        int speed = 0;
        int experience = 0;
        int experienceToRankUp = 0;
        int rank = 1;
        int x = 0;
        int y = 0;
        bool pendingRankUp = false;
        std::vector<AbilityData> abilities;
        std::vector<StatusData> statuses;
        std::vector<std::string> items;
    };

    GameMode mode = GameMode::Fixed;
    int totalLevels = 0;
    int levelNumber = 1;
    Difficulty::Level difficultyLevel = Difficulty::Level::Normal;
    std::vector<Difficulty::Modifier> modifiers;
    int turn = 1;
    int enemyRank = 1;
    bool abilityUsedThisTurn = false;
    int playerIndex = 0;
    int fieldWidth = 0;
    int fieldHeight = 0;
    std::vector<CellData> cells;
    std::vector<FactoryData> factories;
    std::vector<RobotData> robots;
};
