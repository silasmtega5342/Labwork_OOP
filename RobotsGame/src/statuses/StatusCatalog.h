#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "statuses/IStatus.h"

class StatusCatalog {
private:
    std::vector<std::unique_ptr<IStatus>> prototypes_;

    std::string toLower(const std::string& text) const;

public:
    StatusCatalog();

    std::size_t size() const { return prototypes_.size(); }

    std::unique_ptr<IStatus> create(std::size_t index) const;

    std::unique_ptr<IStatus> createByName(const std::string& name) const;
};
