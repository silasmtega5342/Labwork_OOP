#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "abilities/IAbility.h"

class AbilityCatalog {
private:
    std::vector<std::unique_ptr<IAbility>> prototypes_;

public:
    AbilityCatalog();

    std::size_t size() const { return prototypes_.size(); }
    std::string name(std::size_t index) const;

    std::unique_ptr<IAbility> create(std::size_t index) const;

    std::unique_ptr<IAbility> createByName(const std::string& name) const;
};
