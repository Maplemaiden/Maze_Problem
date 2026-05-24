#pragma once

#include "core/Board.h"

#include <iostream>
#include <string>

namespace mizhen {

class ConsoleView {
public:
    void draw(const Board& board) const;
    void showMessage(const std::string& message) const;
    void showBoardMenu(int boardSize) const;
};

}  // namespace mizhen
