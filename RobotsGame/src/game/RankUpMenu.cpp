#include "game/RankUpMenu.h"

RankUpMenu::RankUpMenu(const AbilityCatalog& catalog) : catalog_(catalog) {
}

bool RankUpMenu::open(const Robot& player, bool allowUpgrades) {
    options_.clear();

    for (std::size_t i = 0; i < catalog_.size(); ++i) {
        bool owned = false;
        for (const auto& ability : player.abilities()) {
            if (ability->name() == catalog_.name(i)) owned = true;
        }
        if (!owned) {
            options_.push_back({Option::Kind::Learn, i, catalog_.name(i), 0});
        }
    }

    for (std::size_t i = 0; allowUpgrades && i < player.abilities().size(); ++i) {
        const IAbility& ability = *player.abilities()[i];

        if (ability.clone()->upgrade()) {
            options_.push_back(
                {Option::Kind::Upgrade, i, ability.name(), ability.level()});
        }
    }

    menu_ = SelectionMenu(options_.size());
    return !options_.empty();
}

void RankUpMenu::applySelected(Robot& player) const {
    if (options_.empty()) return;

    const Option& option = options_[menu_.selected()];
    if (option.kind == Option::Kind::Learn) {
        player.addAbility(catalog_.create(option.index));
    } else {
        player.abilities()[option.index]->upgrade();
    }
}
