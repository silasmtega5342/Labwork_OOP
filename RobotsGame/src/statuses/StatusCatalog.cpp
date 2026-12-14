#include "statuses/StatusCatalog.h"

#include <cctype>

#include "statuses/Burning.h"
#include "statuses/Overload.h"
#include "statuses/Shield.h"
#include "statuses/Slowdown.h"

StatusCatalog::StatusCatalog() {
    prototypes_.push_back(std::make_unique<Slowdown>());
    prototypes_.push_back(std::make_unique<Burning>(2, 5));
    prototypes_.push_back(std::make_unique<Shield>(10));
    prototypes_.push_back(std::make_unique<Overload>());
}

std::string StatusCatalog::toLower(const std::string& text) const {
    std::string result = text;
    for (char& symbol : result) {
        symbol = static_cast<char>(
            std::tolower(static_cast<unsigned char>(symbol)));
    }
    return result;
}

std::unique_ptr<IStatus> StatusCatalog::create(std::size_t index) const {
    if (index >= prototypes_.size()) return nullptr;
    return prototypes_[index]->clone();
}

std::unique_ptr<IStatus> StatusCatalog::createByName(const std::string& name) const {
    const std::string wanted = toLower(name);
    for (const auto& prototype : prototypes_) {
        if (toLower(prototype->name()) == wanted) return prototype->clone();
    }
    return nullptr;
}
