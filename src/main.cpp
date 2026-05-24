#include "core/Board.h"
#include "core/Code.h"
#include "view/ConsoleView.h"

#include <iostream>
#include <vector>

using namespace mizhen;

static void demoMergeExamples() {
    ConsoleView view;
    view.showMessage("\n--- 合并规则演示 ---");

    struct Example {
        const char* a;
        const char* b;
    };

    const std::vector<Example> examples = {
        {"A3", "A4"},
        {"B9", "B7"},
        {"D7", "E7"},
        {"A1", "A1"},
    };

    for (const auto& ex : examples) {
        const Code left = Code::fromString(ex.a).value();
        const Code right = Code::fromString(ex.b).value();
        const Code result = Code::merge(left, right);
        std::cout << ex.a << " + " << ex.b << " = " << result.toString() << '\n';
    }
}

static void demoRandomBoards() {
    ConsoleView view;
    const std::vector<int> sizes = {5, 10};

    for (int size : sizes) {
        Board board(size);
        board.randomFillNeutral();
        view.showBoardMenu(size);
        view.draw(board);
        std::cout << "中立代码格数: " << board.neutralCellCount()
                  << " / " << (size * size) << '\n';
    }
}

int main() {
    std::cout << "密阵突围 - 第 1 周演示程序\n";
    std::cout << "============================\n";

    demoMergeExamples();
    demoRandomBoards();

    std::cout << "\n提示: 运行 mizhen_tests 可执行合并与棋盘单元测试。\n";
    return 0;
}
