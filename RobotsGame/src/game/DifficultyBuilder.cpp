#include "game/DifficultyBuilder.h"

#include <algorithm>
#include <set>
#include <vector>

#include "saving/EnumNames.h"

DifficultyBuilder::DifficultyBuilder(unsigned seed) : random_(seed) {
}

Difficulty DifficultyBuilder::build(Difficulty::Level level) {
    std::size_t count = 0;
    switch (level) {
        case Difficulty::Level::Easy:   count = 0; break;
        case Difficulty::Level::Normal: count = 1; break;
        case Difficulty::Level::Hard:   count = 2; break;
    }

    std::vector<Difficulty::Modifier> all = EnumNames().allModifiers();
    std::shuffle(all.begin(), all.end(), random_);

    std::set<Difficulty::Modifier> chosen(all.begin(),
                                          all.begin() + static_cast<std::ptrdiff_t>(count));
    return Difficulty(level, chosen);
}
