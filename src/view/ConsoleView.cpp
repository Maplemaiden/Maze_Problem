#include "view/ConsoleView.h"

#include "core/Types.h"

#include <iostream>

namespace mizhen {

void ConsoleView::draw(const Board& board) const {
    std::cout << "\n===== 密阵突围 棋盘 (" << board.size() << "x" << board.size() << ") =====\n";
    std::cout << board.render();
    std::cout << "图例: 每格代码(字母A-E+数字0-9) | -- 空白格 | 代码* 玩家1 | 代码# 玩家2\n";
}

void ConsoleView::draw(const Game& game) const {
    std::cout << '\n' << game.statusText() << '\n';
    std::cout << "===== 棋盘 (" << game.board().size() << "x" << game.board().size()
              << ")  行↓ 列→ =====\n";

    std::vector<const Player*> players;
    for (const Player* p : game.allPlayers()) {
        players.push_back(p);
    }
    std::cout << game.board().render(players);

    for (const Player* pl : players) {
        if (pl->pieces().empty()) continue;
        std::cout << pl->name() << " 棋子: ";
        for (const Piece& piece : pl->pieces()) {
            const char mark = (piece.camp() == Camp::Player2) ? '#' : '*';
            std::cout << piece.code().toString() << mark << '(' << piece.row() << ','
                      << piece.col() << ") ";
        }
        std::cout << '\n';
    }

    if (game.config().mode == GameMode::Solo) {
        std::cout << "图例: 每格有代码(如A3) | -- 空白格 | 带*的是你的棋子\n";
    } else {
        std::cout << "图例: 每格有代码(如A3) | -- 空白格 | * 玩家1棋子 | # 玩家2棋子\n";
    }
    std::cout << "可移动方向: " << game.movableDirectionsHint(game.activeCamp()) << '\n';
    std::cout << "提示: 只有相邻格「字母相同或数字相同」才能移动/合并\n";
}

void ConsoleView::showMessage(const std::string& message) const {
    std::cout << message << '\n';
}

void ConsoleView::showBoardMenu(int boardSize) const {
    std::cout << "棋盘规格: " << boardSize << "x" << boardSize
              << " | 每人可选初始棋子: " << initialPieceCount(boardSize) << " 枚\n";
}

void ConsoleView::showHelp(bool blankPhase) const {
    std::cout << "\n--- 操作说明 ---\n";
    std::cout << "移动: W上 S下 A左 D右（亦可用数字 8/2/4/6）\n";
    if (blankPhase) {
        std::cout << "空白格阶段: 可继续移动，按 Q 主动停止本回合\n";
    }
    std::cout << "P 存档到 data/save/slot1.sav | H 规则摘要 | R 完整规则\n";
}

void ConsoleView::showRules() const {
    std::cout << "\n======== 密阵突围 规则摘要 ========\n";
    std::cout << "1. 每回合选一个方向，己方所有棋子联动移动（按棋子编号升序）\n";
    std::cout << "2. 棋子离开后原格变空白；空白格内可连续移动，不合并、不得分\n";
    std::cout << "3. 合并四类：字母同数字异→数字相加；数字同字母异→字母 mod5；\n";
    std::cout << "   完全相同→不变；均不同→不可合并（阻挡）\n";
    std::cout << "4. 合并中立或敌方棋子后立即结束本回合；吃子 +1 分\n";
    std::cout << "5. 奖励：单回合吃 3 枚 +5、吃 5 枚 +10、全歼 +20\n";
    std::cout << "6. 跳过：无合并且仅空白格移动后停止，或无法移动\n";
    std::cout << "7. 结束：连续跳过 2 次 / 全歼 / 回合上限；胜负以分数为准\n";
    std::cout << "==================================\n";
}

void ConsoleView::showGameEnd(const Game& game) const {
    std::cout << "\n========== 游戏结束 ==========\n";
    std::cout << "原因: " << game.endInfo().reason << '\n';
    std::cout << game.player(Camp::Player1).name() << " 得分: "
              << game.scores().score(Camp::Player1) << '\n';
    if (game.config().mode != GameMode::Solo) {
        const std::string name2 =
            game.config().mode == GameMode::PvE ? "AI" : game.player(Camp::Player2).name();
        std::cout << name2 << " 得分: " << game.scores().score(Camp::Player2) << '\n';
    }
    if (!game.endInfo().isDraw) {
        const std::string winner =
            game.endInfo().winner == Camp::Player1 ? game.player(Camp::Player1).name()
                                                   : (game.config().mode == GameMode::PvE
                                                          ? "AI"
                                                          : game.player(Camp::Player2).name());
        std::cout << "获胜方: " << winner << '\n';
    } else {
        std::cout << "平局\n";
    }
    std::cout << "=============================\n";
}

void ConsoleView::showMainMenu() const {
    std::cout << "\n======== 密阵突围 主菜单 ========\n";
    std::cout << "1. 新游戏\n";
    std::cout << "2. 读取存档\n";
    std::cout << "3. 排行榜\n";
    std::cout << "4. 规则说明\n";
    std::cout << "5. 退出\n";
    std::cout << "================================\n";
    std::cout << "请选择: ";
}

void ConsoleView::showModeMenu() const {
    std::cout << "\n--- 选择游戏模式 ---\n";
    std::cout << "1. 单人模式 (Solo)\n";
    std::cout << "2. 双人对战 (PvP)\n";
    std::cout << "3. 人机对战 (PvE)\n";
    std::cout << "请选择: ";
}

}  // namespace mizhen
