#pragma once

#include <memory>
#include <optional>
#include <string>

#include "abilities/AbilityRole.h"
#include "entities/Position.h"

class Robot;
class GameState;

class IAbility {
public:
    virtual ~IAbility() = default;

    virtual std::string name() const = 0;
    virtual AbilityRole role() const = 0;
    virtual int energyCost() const = 0;
    virtual int range() const = 0;
    virtual bool needsTarget() const = 0;
    virtual int level() const = 0;

    virtual bool use(Robot& user, GameState& state,
                     const std::optional<Position>& target) = 0;

    virtual std::unique_ptr<IAbility> clone() const = 0;
    virtual bool upgrade() = 0;
};
