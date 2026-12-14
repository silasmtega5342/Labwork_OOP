#pragma once

#include <memory>
#include <string>

class Robot;

class IItem {
public:
    virtual ~IItem() = default;

    virtual std::string name() const = 0;
    virtual void use(Robot& robot) = 0;
    virtual std::unique_ptr<IItem> clone() const = 0;
};
