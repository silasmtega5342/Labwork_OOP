#pragma once

#include <memory>
#include <string>
#include <vector>

#include "statuses/IStatus.h"

class StatusRegistry {
private:
    std::vector<std::unique_ptr<IStatus>> prototypes_;

public:
    StatusRegistry();

    std::unique_ptr<IStatus> restore(const std::string& name,
                                     const std::vector<int>& parameters) const;
};
