#include "ai/AIStrategy.h"
#include "core/ConsoleUtf8.h"
#include "core/Game.h"
#include "core/MoveTypes.h"
#include "io/ConfigManager.h"
#include "io/RecordManager.h"
#include "io/ReplayLogger.h"
#include "io/SaveManager.h"
#include "view/ConsoleView.h"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <limits>
#include <random>
#include <string>

using namespace mizhen;

static int readInt(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::cout << prompt;
        int value = 0;
        if (std::cin >> value && value >= minVal && value <= maxVal) {
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "输入无效，请输入 " << minVal << "～" << maxVal << " 的整数。\n";
    }
}

static std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string line;
    std::getline(std::cin, line);
    if (line.empty()) return "玩家";
    return line;
}

static int chooseBoardSize() {
    std::cout << "\n--- 选择棋盘规格 ---\n";
    std::cout << "1. 5×5  (每人 1 枚棋子)\n";
    std::cout << "2. 10×10 (每人 2 枚)\n";
    std::cout << "3. 15×15 (每人 3 枚)\n";
    std::cout << "4. 20×20 (每人 4 枚)\n";
    std::cout << "5. 25×25 (每人 5 枚)\n";
    const int choice = readInt("请选择 (1-5): ", 1, 5);
    const int sizes[] = {5, 10, 15, 20, 25};
    return sizes[choice - 1];
}

static GameConfig createConfigFromUser(ConsoleView& view) {
    GameConfig defaults = ConfigManager::load();
    GameConfig config = defaults;

    view.showModeMenu();
    const int modeChoice = readInt("", 1, 3);
    if (modeChoice == 1) config.mode = GameMode::Solo;
    else if (modeChoice == 2) config.mode = GameMode::PvP;
    else config.mode = GameMode::PvE;

    config.boardSize = chooseBoardSize();
    view.showBoardMenu(config.boardSize);
    config.maxRounds = readInt("回合上限 (1-999): ", 1, 999);

    if (config.mode == GameMode::PvE) {
        const int diff = readInt("AI 难度 (1=简单 2=普通): ", 1, 2);
        config.aiDifficulty = (diff == 1) ? AIDifficulty::Easy : AIDifficulty::Normal;
        config.player2Name = "AI";
    }

    if (config.mode == GameMode::PvP) {
        config.player1Name = readLine("玩家1名称（回车默认「玩家1」）: ");
        if (config.player1Name == "玩家") config.player1Name = "玩家1";
        config.player2Name = readLine("玩家2名称（回车默认「玩家2」）: ");
        if (config.player2Name == "玩家") config.player2Name = "玩家2";
    } else if (config.mode == GameMode::Solo) {
        config.player1Name = readLine("玩家名称（回车默认「玩家」）: ");
    }

    char seedChoice = 'n';
    std::cout << "使用固定随机种子? (y/n): ";
    if (std::cin >> seedChoice) {
        if (seedChoice == 'y' || seedChoice == 'Y') {
            config.useFixedSeed = true;
            config.seed = static_cast<unsigned>(readInt("种子值 (0-999999): ", 0, 999999));
        } else {
            config.useFixedSeed = false;
        }
    } else {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        config.useFixedSeed = false;
    }
    return config;
}

static void selectPiecesForCamp(Game& game, ConsoleView& view, Camp camp) {
    const int need = initialPieceCount(game.config().boardSize);
    const std::string who = game.player(camp).name();
    view.showMessage("\n--- " + who + " 选择初始棋子 (" + std::to_string(need) + " 枚) ---");
    view.draw(game);

    while (static_cast<int>(game.player(camp).pieces().size()) < need) {
        const int index = static_cast<int>(game.player(camp).pieces().size()) + 1;
        std::cout << '\n' << who << " 第 " << index << " 枚棋子:\n";
        const int row = readInt("  行: ", 0, game.board().size() - 1);
        const int col = readInt("  列: ", 0, game.board().size() - 1);
        if (!game.selectInitialPiece(camp, row, col)) {
            view.showMessage("无法选子：坐标越界、格非中立、或已被选取。请重新输入。");
            continue;
        }
        view.draw(game);
    }
}

static void selectAIInitialPieces(Game& game, ConsoleView& view) {
    const int need = initialPieceCount(game.config().boardSize);
    std::vector<std::pair<int, int>> candidates;
    for (int r = 0; r < game.board().size(); ++r) {
        for (int c = 0; c < game.board().size(); ++c) {
            if (game.board().at(r, c).hasNeutralCode()) {
                candidates.emplace_back(r, c);
            }
        }
    }

    std::mt19937 rng(std::random_device{}());
    std::shuffle(candidates.begin(), candidates.end(), rng);

    int picked = 0;
    for (const auto& [r, c] : candidates) {
        if (picked >= need) break;
        if (game.selectInitialPiece(Camp::Player2, r, c)) {
            ++picked;
        }
    }
    view.showMessage("AI 已完成选子。");
    view.draw(game);
}

static bool runAITurn(Game& game, AIStrategy& ai) {
    if (game.phase() == TurnPhase::BlankSliding) {
        if (ai.shouldStopBlank(game, Camp::Player2)) {
            game.stopBlankMove();
            return true;
        }
    }
    const Direction dir = ai.chooseDirection(game, Camp::Player2);
    game.executeDirection(dir);
    return true;
}

static bool processHumanTurn(Game& game, ConsoleView& view) {
    const bool blankPhase = game.phase() == TurnPhase::BlankSliding;
    view.showHelp(blankPhase);

    std::cout << "\n" << game.player(game.activeCamp()).name() << " 请输入";
    if (blankPhase) std::cout << " (Q停止)";
    std::cout << ": ";

    char input = ' ';
    std::cin >> input;

    if ((input == 'q' || input == 'Q') && blankPhase) {
        game.stopBlankMove();
        return true;
    }
    if (input == 'p' || input == 'P') {
        if (SaveManager::save(game, "data/save/slot1.sav")) {
            view.showMessage("已保存到 data/save/slot1.sav（读档选槽位 1）");
        } else {
            view.showMessage("存档失败。");
        }
        return true;
    }
    if (input == 'h' || input == 'H') {
        view.showHelp(blankPhase);
        return true;
    }
    if (input == 'r' || input == 'R') {
        view.showRules();
        return true;
    }

    Direction dir;
    if (!parseDirection(input, dir)) {
        view.showMessage("无效指令。请使用 W/A/S/D 移动"
                         + std::string(blankPhase ? "，Q 停止" : "")
                         + "，H 帮助，R 规则。");
        return true;
    }

    const Camp camp = game.activeCamp();
    const int roundBefore = game.turn().roundIndex();
    const int skipsBefore = game.player(camp).consecutiveSkips();

    game.executeDirection(dir);

    if (game.status() == GameStatus::Playing && game.turn().roundIndex() > roundBefore &&
        game.player(camp).consecutiveSkips() > skipsBefore) {
        view.showMessage(
            "该方向无法移动：相邻格字母与数字都不同则不可合并，会被阻挡。"
            "本回合记为跳过（连续跳过 2 次将结束游戏）。");
        view.showMessage("当前可尝试方向: " + game.movableDirectionsHint(camp));
    }
    return true;
}

static void runGameLoop(Game& game, ConsoleView& view) {
    ReplayLogger replay("data/replay/last.log");
    game.setReplayLogger(replay.isOpen() ? &replay : nullptr);

    AIStrategy ai(game.config().aiDifficulty);
    const auto startTime = std::chrono::steady_clock::now();

    view.showMessage("\n--- 对局开始 ---");

    while (game.status() == GameStatus::Playing) {
        view.draw(game);

        const Camp active = game.activeCamp();
        const bool isAITurn =
            game.config().mode == GameMode::PvE && active == Camp::Player2;

        if (isAITurn) {
            view.showMessage("AI 思考中...");
            runAITurn(game, ai);
        } else {
            processHumanTurn(game, view);
        }
    }

    view.draw(game);
    view.showGameEnd(game);

    const auto endTime = std::chrono::steady_clock::now();
    const int durationSec = static_cast<int>(
        std::chrono::duration_cast<std::chrono::seconds>(endTime - startTime).count());
    RecordManager::append(game, durationSec);
    view.showMessage("战绩已写入 data/records.csv");
}

static void startNewGame(ConsoleView& view) {
    GameConfig config = createConfigFromUser(view);
    Game game(config);

    selectPiecesForCamp(game, view, Camp::Player1);
    if (config.mode == GameMode::PvP) {
        selectPiecesForCamp(game, view, Camp::Player2);
    } else if (config.mode == GameMode::PvE) {
        selectAIInitialPieces(game, view);
    }

    if (!game.isReadyToStart()) {
        view.showMessage("选子未完成，无法开始。");
        return;
    }
    runGameLoop(game, view);
}

static void loadSavedGame(ConsoleView& view) {
    const int slot = readInt("读取存档槽位 (1-3): ", 1, 3);
    const std::string path = "data/save/slot" + std::to_string(slot) + ".sav";

    GameConfig config = ConfigManager::load();
    Game game(config);
    if (!SaveManager::load(path, game)) {
        view.showMessage("读取失败: " + path);
        return;
    }
    view.showMessage("读取成功: " + path);
    if (game.status() == GameStatus::Finished) {
        view.draw(game);
        view.showGameEnd(game);
        return;
    }
    runGameLoop(game, view);
}

int main() {
    setupConsoleUtf8();
    ConsoleView view;
    view.showMessage("密阵突围 C++ 实训 - 第 4 周版本");

    while (true) {
        view.showMainMenu();
        const int choice = readInt("", 1, 5);
        if (choice == 1) {
            startNewGame(view);
        } else if (choice == 2) {
            loadSavedGame(view);
        } else if (choice == 3) {
            RecordManager::showLeaderboard(10);
        } else if (choice == 4) {
            view.showRules();
        } else {
            view.showMessage("再见！");
            break;
        }
    }
    return 0;
}
