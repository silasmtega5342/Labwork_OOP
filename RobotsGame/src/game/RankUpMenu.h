#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "abilities/AbilityCatalog.h"
#include "entities/Robot.h"
#include "input/SelectionMenu.h"

class RankUpMenu {
public:
    struct Option {
        enum class Kind { Learn, Upgrade };

        Kind kind;
        std::size_t index;
        std::string abilityName;
        int abilityLevel;
    };

private:
    const AbilityCatalog& catalog_;
    std::vector<Option> options_;
    SelectionMenu menu_;

public:
    explicit RankUpMenu(const AbilityCatalog& catalog);

    bool open(const Robot& player, bool allowUpgrades);

    void moveUp() { menu_.moveUp(); }
    void moveDown() { menu_.moveDown(); }

    const std::vector<Option>& options() const { return options_; }
    std::size_t selected() const { return menu_.selected(); }

    void applySelected(Robot& player) const;
};
