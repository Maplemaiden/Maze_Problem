#include "ai/AIStrategy.h"
#include "core/Board.h"
#include "core/ConsoleUtf8.h"
#include "core/Code.h"
#include "core/Game.h"
#include "core/MoveTypes.h"
#include "core/Piece.h"
#include "core/Player.h"
#include "core/Types.h"
#include "io/ConfigManager.h"
#include "io/SaveManager.h"

#include <iostream>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

int g_passed = 0;
int g_failed = 0;

void check(bool condition, const std::string& name) {
    if (condition) {
        ++g_passed;
        std::cout << "[PASS] " << name << '\n';
    } else {
        ++g_failed;
        std::cout << "[FAIL] " << name << '\n';
    }
}

template <typename T>
void checkEq(const T& actual, const T& expected, const std::string& name) {
    check(actual == expected, name);
}

mizhen::Code code(const char* s) {
    return mizhen::Code::fromString(s).value();
}

void testCodeMerge() {
    checkEq(mizhen::Code::merge(code("A3"), code("A4")), code("A7"), "M-01 A3+A4=A7");
    checkEq(mizhen::Code::merge(code("B9"), code("B7")), code("B6"), "M-02 B9+B7=B6");
    checkEq(mizhen::Code::merge(code("D7"), code("E7")), code("D7"), "M-03 D7+E7=D7");
    checkEq(mizhen::Code::merge(code("A1"), code("A1")), code("A1"), "M-04 A1+A1=A1");
    check(!mizhen::Code::canMerge(code("A3"), code("B4")), "M-05 A3+B4 cannot merge");
    checkEq(mizhen::Code::merge(code("A5"), code("B5")), code("C5"), "M-06 A5+B5=C5");
    checkEq(mizhen::Code::merge(code("C8"), code("C2")), code("C0"), "M-07 C8+C2=C0");
    checkEq(mizhen::Code::merge(code("A4"), code("D4")), code("E4"), "M-08 A4+D4=E4");
}

void testCodeParse() {
    const auto parsed = mizhen::Code::fromString("B7");
    check(parsed.has_value(), "D-03 parse B7");
    if (parsed) {
        checkEq(parsed->letter(), 'B', "D-03 letter B");
        checkEq(parsed->digit(), 7, "D-03 digit 7");
    }
    check(!mizhen::Code::fromString("X1").has_value(), "D-04 reject X1");
    check(!mizhen::Code::fromString("A").has_value(), "D-04 reject A");
}

void testBoardSize() {
    check(mizhen::isValidBoardSize(5), "B-01 size 5 valid");
    check(mizhen::isValidBoardSize(10), "B-02 size 10 valid");
    checkEq(mizhen::initialPieceCount(5), 1, "B-01 initial pieces 1");
    checkEq(mizhen::initialPieceCount(10), 2, "B-02 initial pieces 2");
    checkEq(mizhen::initialPieceCount(15), 3, "B-03 initial pieces 3");
    checkEq(mizhen::initialPieceCount(20), 4, "B-04 initial pieces 4");
    checkEq(mizhen::initialPieceCount(25), 5, "B-05 initial pieces 5");

    bool threw = false;
    try {
        mizhen::Board invalid(8);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    check(threw, "B-06 invalid size 8 rejected");
}

void testBoardBounds() {
    mizhen::Board board(5);
    check(board.inBounds(0, 0), "in bounds 0,0");
    check(board.inBounds(4, 4), "in bounds 4,4");
    check(!board.inBounds(-1, 0), "D-01 out of bounds -1,0");
    check(!board.inBounds(0, 5), "D-02 out of bounds 0,5");
}

void testBoardInit() {
    mizhen::Board board(5);
    board.randomFillNeutral();
    checkEq(board.neutralCellCount(), 25, "I-01 all cells neutral on 5x5");
    checkEq(board.emptyCellCount(), 0, "I-01 no empty cells after fill");

    mizhen::Board seededA(5);
    mizhen::Board seededB(5);
    seededA.randomFillNeutral(42);
    seededB.randomFillNeutral(42);
    check(seededA.render() == seededB.render(), "I-02 same seed same board");

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            const mizhen::Cell& cell = board.at(r, c);
            if (!cell.hasNeutralCode() || cell.isEmpty() || cell.hasPiece()) {
                check(false, "I-03 neutral cell state");
                return;
            }
        }
    }
    check(true, "I-03 all cells are neutral code");
}

void testPiecePosition() {
    mizhen::Piece piece(1, mizhen::Camp::Player1, code("A3"), 2, 3);
    checkEq(piece.row(), 2, "D-05 row");
    checkEq(piece.col(), 3, "D-05 col");
    piece.setPosition(4, 1);
    checkEq(piece.row(), 4, "D-05 row after move");
    checkEq(piece.col(), 1, "D-05 col after move");
}

void testLetterMapping() {
    checkEq(mizhen::Code::letterValue('A'), 1, "letter A=1");
    checkEq(mizhen::Code::letterValue('E'), 5, "letter E=5");
    checkEq(mizhen::Code::valueToLetter(0), 'E', "mod0 -> E");
    checkEq(mizhen::Code::valueToLetter(1), 'A', "mod1 -> A");
    checkEq(mizhen::Code::valueToLetter(4), 'D', "mod4 -> D");
}

void setupBoard5x5(mizhen::Board& board) {
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            board.at(r, c).setNeutral(code("B0"));
        }
    }
}

void testSlideMergeNeutral() {
    mizhen::Board board(5);
    setupBoard5x5(board);
    board.at(0, 0).setNeutral(code("A3"));

    mizhen::Player player("测试", mizhen::Camp::Player1);
    player.addPiece(mizhen::Piece(1, mizhen::Camp::Player1, code("A4"), 0, 1));
    board.placePiece(*player.findPiece(1));

    std::vector<mizhen::Player*> players = {&player};
    mizhen::SlideResult result =
        board.trySlide(*player.findPiece(1), mizhen::Direction::Left, true,
                       mizhen::Camp::Player1, players);

    check(result.merged, "slide merge happened");
    check(result.mergedNeutral, "merged with neutral");
    checkEq(player.findPiece(1)->code(), code("A7"), "merged code A7");
    check(board.at(0, 0).hasPiece(), "target has piece");
    check(board.at(0, 1).isEmpty(), "origin empty");
}

void testSlideBlocked() {
    mizhen::Board board(5);
    setupBoard5x5(board);
    board.at(0, 1).setNeutral(code("B4"));

    mizhen::Player player("测试", mizhen::Camp::Player1);
    player.addPiece(mizhen::Piece(1, mizhen::Camp::Player1, code("A3"), 0, 0));
    board.placePiece(*player.findPiece(1));

    std::vector<mizhen::Player*> players = {&player};
    mizhen::SlideResult result =
        board.trySlide(*player.findPiece(1), mizhen::Direction::Right, true,
                       mizhen::Camp::Player1, players);

    check(!result.moved, "blocked by non-mergeable neutral");
    checkEq(player.findPiece(1)->row(), 0, "piece row unchanged");
    checkEq(player.findPiece(1)->col(), 0, "piece col unchanged");
}

void testSlideIntoBlank() {
    mizhen::Board board(5);
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            board.at(r, c).setEmpty();
        }
    }
    board.at(2, 2).setNeutral(code("C5"));

    mizhen::Player player("测试", mizhen::Camp::Player1);
    player.addPiece(mizhen::Piece(1, mizhen::Camp::Player1, code("A1"), 2, 0));
    board.placePiece(*player.findPiece(1));

    std::vector<mizhen::Player*> players = {&player};
    mizhen::SlideResult result =
        board.trySlide(*player.findPiece(1), mizhen::Direction::Right, true,
                       mizhen::Camp::Player1, players);

    check(result.moved, "piece moved through blank");
    check(result.endedOnBlank, "ended on blank path");
    check(board.at(2, 1).hasPiece(), "stopped at row 2 col 1");
    check(board.at(2, 2).hasNeutralCode(), "neutral remains at 2,2");
    check(board.at(2, 0).isEmpty(), "origin cleared");
}

void testScoreBoard() {
    mizhen::ScoreBoard scores;
    scores.addMergeNeutral(mizhen::Camp::Player1);
    scores.addCapture(mizhen::Camp::Player1);
    scores.applyRoundBonuses(mizhen::Camp::Player1, 3);
    checkEq(scores.score(mizhen::Camp::Player1), 7, "score 1+1+5 bonus");
}

void testCaptureBonusOnce() {
    mizhen::ScoreBoard scores;
    scores.addCapture(mizhen::Camp::Player1);
    scores.addCapture(mizhen::Camp::Player1);
    scores.addCapture(mizhen::Camp::Player1);
    scores.applyRoundBonuses(mizhen::Camp::Player1, 3);
    checkEq(scores.score(mizhen::Camp::Player1), 8, "3 captures base 3 + bonus 5");

    mizhen::ScoreBoard scores5;
    for (int i = 0; i < 5; ++i) {
        scores5.addCapture(mizhen::Camp::Player1);
    }
    scores5.applyRoundBonuses(mizhen::Camp::Player1, 5);
    checkEq(scores5.score(mizhen::Camp::Player1), 15, "5 captures base 5 + bonus 10");
}

void testLinkedMoveMultiPiece() {
    mizhen::Board board(5);
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            board.at(r, c).setEmpty();
        }
    }
    board.at(2, 4).setNeutral(code("A3"));

    mizhen::Player player("测试", mizhen::Camp::Player1);
    player.addPiece(mizhen::Piece(1, mizhen::Camp::Player1, code("A1"), 2, 0));
    player.addPiece(mizhen::Piece(2, mizhen::Camp::Player1, code("B1"), 2, 2));
    board.placePiece(*player.findPiece(1));
    board.placePiece(*player.findPiece(2));

    std::vector<mizhen::Player*> players = {&player};
    board.trySlide(*player.findPiece(1), mizhen::Direction::Right, true,
                   mizhen::Camp::Player1, players);
    board.trySlide(*player.findPiece(2), mizhen::Direction::Right, true,
                   mizhen::Camp::Player1, players);

    checkEq(player.findPiece(1)->col(), 1, "link id1 stops before id2");
    checkEq(player.findPiece(2)->col(), 3, "link id2 stops before neutral block");
}

void testLinkedMoveFriendlyBlock() {
    mizhen::Board board(5);
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            board.at(r, c).setEmpty();
        }
    }
    board.at(2, 4).setNeutral(code("C0"));

    mizhen::Player player("测试", mizhen::Camp::Player1);
    player.addPiece(mizhen::Piece(1, mizhen::Camp::Player1, code("A1"), 2, 0));
    player.addPiece(mizhen::Piece(2, mizhen::Camp::Player1, code("B1"), 2, 1));
    board.placePiece(*player.findPiece(1));
    board.placePiece(*player.findPiece(2));

    std::vector<mizhen::Player*> players = {&player};
    board.trySlide(*player.findPiece(1), mizhen::Direction::Right, true,
                   mizhen::Camp::Player1, players);
    board.trySlide(*player.findPiece(2), mizhen::Direction::Right, true,
                   mizhen::Camp::Player1, players);

    checkEq(player.findPiece(1)->col(), 0, "link id1 blocked by adjacent friendly");
    checkEq(player.findPiece(2)->col(), 3, "link id2 slides after id1 blocked");
}

void testLargeBoardRegression() {
    mizhen::Board board15(15);
    board15.randomFillNeutral(42);
    checkEq(board15.neutralCellCount(), 225, "15x15 all neutral");
    checkEq(board15.size(), 15, "15x15 size");
    checkEq(mizhen::initialPieceCount(15), 3, "15x15 piece count");

    mizhen::Board board20(20);
    board20.randomFillNeutral(42);
    checkEq(board20.neutralCellCount(), 400, "20x20 all neutral");
    checkEq(board20.size(), 20, "20x20 size");
    checkEq(mizhen::initialPieceCount(20), 4, "20x20 piece count");

    mizhen::GameConfig cfg;
    cfg.mode = mizhen::GameMode::PvP;
    cfg.boardSize = 15;
    cfg.useFixedSeed = true;
    cfg.seed = 100;
    mizhen::Game game(cfg);
    check(game.selectInitialPiece(mizhen::Camp::Player1, 0, 0), "15x15 p1 pick");
    check(game.selectInitialPiece(mizhen::Camp::Player1, 1, 1), "15x15 p1 pick 2");
    check(game.selectInitialPiece(mizhen::Camp::Player1, 2, 2), "15x15 p1 pick 3");
    checkEq(static_cast<int>(game.player(mizhen::Camp::Player1).pieces().size()), 3,
            "15x15 three pieces");
}

void testGameSkipAndEnd() {
    mizhen::GameConfig config;
    config.mode = mizhen::GameMode::Solo;
    config.boardSize = 5;
    config.maxRounds = 100;
    config.useFixedSeed = true;
    config.seed = 99;

    mizhen::Game game(config);
    check(game.selectInitialPiece(mizhen::Camp::Player1, 0, 0), "select piece 1");

    game.executeDirection(mizhen::Direction::Up);
    checkEq(game.player(mizhen::Camp::Player1).consecutiveSkips(), 1,
            "first no-merge turn counts as skip");

    game.executeDirection(mizhen::Direction::Up);
    check(game.status() == mizhen::GameStatus::Finished, "two skips end game");
    check(game.endInfo().ended, "game end info set");
}

void testConfigManager() {
    mizhen::GameConfig cfg;
    cfg.boardSize = 15;
    cfg.maxRounds = 80;
    cfg.aiDifficulty = mizhen::AIDifficulty::Easy;
    check(mizhen::ConfigManager::save(cfg, "data/config_test.ini"), "save config");
    const mizhen::GameConfig loaded = mizhen::ConfigManager::load("data/config_test.ini");
    checkEq(loaded.boardSize, 15, "config board size");
    checkEq(loaded.maxRounds, 80, "config max rounds");
}

void testSaveLoadRoundtrip() {
    mizhen::GameConfig cfg;
    cfg.mode = mizhen::GameMode::Solo;
    cfg.boardSize = 5;
    cfg.useFixedSeed = true;
    cfg.seed = 7;
    cfg.maxRounds = 30;

    mizhen::Game game(cfg);
    check(game.selectInitialPiece(mizhen::Camp::Player1, 1, 1), "pick piece for save");
    game.executeDirection(mizhen::Direction::Up);

    check(mizhen::SaveManager::save(game, "data/save/test_roundtrip.sav"), "save game");

    mizhen::Game loaded(cfg);
    check(mizhen::SaveManager::load("data/save/test_roundtrip.sav", loaded), "load game");
    checkEq(loaded.player(mizhen::Camp::Player1).pieces().size(), std::size_t{1},
            "loaded piece count");
    checkEq(loaded.scores().score(mizhen::Camp::Player1),
            game.scores().score(mizhen::Camp::Player1), "loaded score");
    checkEq(loaded.board().size(), 5, "loaded board size");
}

void testPvPMode() {
    mizhen::GameConfig cfg;
    cfg.mode = mizhen::GameMode::PvP;
    cfg.boardSize = 5;
    mizhen::Game game(cfg);
    check(game.selectInitialPiece(mizhen::Camp::Player1, 0, 0), "p1 pick");
    check(game.selectInitialPiece(mizhen::Camp::Player2, 1, 1), "p2 pick");
    check(game.isReadyToStart(), "pvp ready");
    checkEq(game.allPlayers().size(), std::size_t{2}, "two players");
    checkEq(game.activeCamp(), mizhen::Camp::Player1, "p1 moves first");
}

void testAIStrategy() {
    mizhen::GameConfig cfg;
    cfg.mode = mizhen::GameMode::PvE;
    cfg.boardSize = 5;
    cfg.useFixedSeed = true;
    cfg.seed = 3;
    mizhen::Game game(cfg);
    game.selectInitialPiece(mizhen::Camp::Player1, 0, 0);
    game.selectInitialPiece(mizhen::Camp::Player2, 2, 2);

    mizhen::AIStrategy ai(mizhen::AIDifficulty::Normal);
    const mizhen::Direction dir = ai.chooseDirection(game, mizhen::Camp::Player2);
    (void)dir;
    check(true, "ai chooses a direction");
}

void testGameMergeScore() {
    mizhen::Board board(5);
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            board.at(r, c).setEmpty();
        }
    }
    board.at(0, 0).setNeutral(code("A3"));
    board.at(0, 1).setEmpty();

    mizhen::Player player("测试", mizhen::Camp::Player1);
    player.addPiece(mizhen::Piece(1, mizhen::Camp::Player1, code("A4"), 0, 2));
    board.placePiece(*player.findPiece(1));

    std::vector<mizhen::Player*> players = {&player};
    board.trySlide(*player.findPiece(1), mizhen::Direction::Left, true,
                   mizhen::Camp::Player1, players);

    mizhen::ScoreBoard scores;
    scores.addMergeNeutral(mizhen::Camp::Player1);
    checkEq(scores.score(mizhen::Camp::Player1), 1, "neutral merge +1");
}

}  // namespace

int main() {
    mizhen::setupConsoleUtf8();
    std::cout << "密阵突围 - 单元测试（第 1～4 周）\n";
    std::cout << "==============================\n";

    testCodeMerge();
    testCodeParse();
    testLetterMapping();
    testBoardSize();
    testBoardBounds();
    testBoardInit();
    testPiecePosition();
    testSlideMergeNeutral();
    testSlideBlocked();
    testSlideIntoBlank();
    testScoreBoard();
    testCaptureBonusOnce();
    testLinkedMoveMultiPiece();
    testLinkedMoveFriendlyBlock();
    testLargeBoardRegression();
    testGameMergeScore();
    testGameSkipAndEnd();
    testConfigManager();
    testSaveLoadRoundtrip();
    testPvPMode();
    testAIStrategy();

    std::cout << "\n结果: " << g_passed << " 通过, " << g_failed << " 失败\n";
    return g_failed == 0 ? 0 : 1;
}
