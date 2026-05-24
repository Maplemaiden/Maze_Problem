#include "core/Board.h"
#include "core/Code.h"
#include "core/Piece.h"
#include "core/Types.h"

#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>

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

}  // namespace

int main() {
    std::cout << "密阵突围 - 第 1 周单元测试\n";
    std::cout << "==========================\n";

    testCodeMerge();
    testCodeParse();
    testLetterMapping();
    testBoardSize();
    testBoardBounds();
    testBoardInit();
    testPiecePosition();

    std::cout << "\n结果: " << g_passed << " 通过, " << g_failed << " 失败\n";
    return g_failed == 0 ? 0 : 1;
}
