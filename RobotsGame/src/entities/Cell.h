#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "statuses/IStatus.h"

class Robot;

class Cell {
public:
    enum class Type {
        Floor,
        Slow,
        Wall
    };

private:
    Type type_;
    std::vector<std::unique_ptr<IStatus>> statuses_;

public:
    explicit Cell(Type type = Type::Floor);

    Type getType() const;
    bool isPassable() const;
    int cost() const;

    void addStatus(std::unique_ptr<IStatus> status);
    bool hasStatuses() const { return !statuses_.empty(); }
    std::size_t statusCount() const { return statuses_.size(); }
    const std::vector<std::unique_ptr<IStatus>>& statuses() const { return statuses_; }

    void onEnter(Robot& robot);

    Cell(Cell&&) noexcept = default;
    Cell& operator=(Cell&&) noexcept = default;
    Cell(const Cell&) = delete;
    Cell& operator=(const Cell&) = delete;
};
