#include "input/SelectionMenu.h"

SelectionMenu::SelectionMenu(std::size_t optionCount)
    : optionCount_(optionCount), selected_(0) {
}

void SelectionMenu::moveUp() {
    if (optionCount_ == 0) return;
    selected_ = (selected_ + optionCount_ - 1) % optionCount_;
}

void SelectionMenu::moveDown() {
    if (optionCount_ == 0) return;
    selected_ = (selected_ + 1) % optionCount_;
}
