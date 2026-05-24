#pragma once

namespace mizhen {

enum class Camp { Player1, Player2, Neutral };

enum class CellType { NeutralCode, Empty, Piece };

enum class Direction { Up, Down, Left, Right };

// 合法棋盘边长
constexpr int VALID_BOARD_SIZES[] = {5, 10, 15, 20, 25};

inline bool isValidBoardSize(int size) {
    for (int s : VALID_BOARD_SIZES) {
        if (s == size) return true;
    }
    return false;
}

// 棋盘边长 → 每人初始棋子数
inline int initialPieceCount(int boardSize) {
    switch (boardSize) {
        case 5:  return 1;
        case 10: return 2;
        case 15: return 3;
        case 20: return 4;
        case 25: return 5;
        default: return 0;
    }
}

}  // namespace mizhen
