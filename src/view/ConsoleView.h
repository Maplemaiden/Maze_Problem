#pragma once

#include "core/Game.h"

#include <string>

namespace mizhen {

class ConsoleView {
public:
    void draw(const Board& board) const;
    void draw(const Game& game) const;
    void showMessage(const std::string& message) const;
    void showBoardMenu(int boardSize) const;
    void showHelp(bool blankPhase) const;
    void showRules() const;
    void showGameEnd(const Game& game) const;
    void showMainMenu() const;
    void showModeMenu() const;
};

}  // namespace mizhen
