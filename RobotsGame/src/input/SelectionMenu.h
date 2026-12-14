#pragma once

#include <cstddef>

class SelectionMenu {
private:
    std::size_t optionCount_;
    std::size_t selected_;

public:
    explicit SelectionMenu(std::size_t optionCount = 0);

    void moveUp();
    void moveDown();

    std::size_t selected() const { return selected_; }
    std::size_t size() const { return optionCount_; }
};
