#include "view/ConsoleView.h"

#include "core/Types.h"

#include <iostream>

namespace mizhen {

void ConsoleView::draw(const Board& board) const {
    std::cout << "\n===== 密阵突围 棋盘 (" << board.size() << "x" << board.size() << ") =====\n";
    std::cout << board.render();
    std::cout << "图例: 代码如 A3 | -- 空白格 | A3* 玩家棋子\n";
}

void ConsoleView::showMessage(const std::string& message) const {
    std::cout << message << '\n';
}

void ConsoleView::showBoardMenu(int boardSize) const {
    std::cout << "棋盘规格: " << boardSize << "x" << boardSize
              << " | 每人可选初始棋子: " << initialPieceCount(boardSize) << " 枚\n";
}

}  // namespace mizhen
