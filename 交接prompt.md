# 密阵突围 C++ 实训 — 项目交接 Prompt

> 将以下内容复制给新的 AI 助手或协作者，即可快速接手本项目。

---

## 你是新的开发助手，请接手以下 C++ 实训项目

### 项目概述

- **项目名称**：密阵突围（基于《最强大脑》益智挑战）
- **工作目录**：`c:\Users\yoimi\迷阵突围`
- **GitHub 仓库**：https://github.com/Maplemaiden/Maze_Problem
- **语言/标准**：C++17，控制台应用
- **规则文档**：`密阵突围.docx`、`开题报告.md`

### 游戏规则摘要

- 棋盘 5×5～25×25，格子含字母 A–E + 数字 0–9 的「代码」
- 联动移动：一次选方向，己方所有棋子同步尝试移动（按 **棋子 id 升序** 依次更新棋盘）
- 合并四类：字母同数字异 / 数字同字母异 / 完全相同 / 均不同（不可合并）
- 空白格：棋子离开后变空；空白格内可连续移动，不合并；Q 主动停止
- 合并中立或敌方 → 立即结束回合并计分
- 跳过：本回合无合并且仅空白格移动后停止 / 无法移动
- 结束：连续跳过 2 次 / 全歼 / 回合上限；**胜负以分数为准**

### 当前进度（第 1～3 周已完成）

| 周次 | 状态 | 主要内容 |
|------|------|----------|
| 第 1 周 | ✅ | `Code`/`Cell`/`Piece`/`Board`、合并规则、单元测试 |
| 第 2 周 | ✅ | `trySlide`、回合状态机、计分、单人可玩 |
| 第 3 周 | ✅ | Solo/PvP/PvE、AI、存档/战绩/回放、主菜单 |
| 第 4 周 | ⏳ 待做 | 联调测试、Bug 修复、文档答辩、可选 GUI |

**测试状态**：`build\mizhen_tests.exe` — **72 项全部通过**

### 目录结构（实际）

```
迷阵突围/
├── src/
│   ├── core/       # Code, Cell, Piece, Board, Game, Player, ScoreBoard, TurnManager, GameState
│   ├── ai/         # AIStrategy（easy/normal 贪心）
│   ├── io/         # ConfigManager, SaveManager, RecordManager, ReplayLogger
│   ├── view/       # ConsoleView
│   └── main.cpp    # 主菜单 + 三种模式游戏循环
├── tests/test_main.cpp
├── data/
│   ├── config.ini
│   ├── save/*.sav
│   ├── records.csv
│   └── replay/last.log
├── docs/           # week1/2/3 用例与手工测试记录
├── scripts/        # gen_week1/2/3_report.py 生成 Word 工作报告
├── build.bat       # MinGW 一键编译（推荐）
├── CMakeLists.txt
├── compile_commands.json
└── 开题报告.md / 第N周工作报告.docx
```

### 构建与运行

```powershell
cd c:\Users\yoimi\迷阵突围
.\build.bat
.\build\mizhen_app.exe      # 主程序（主菜单）
.\build\mizhen_tests.exe      # 单元测试
```

- 编译器路径：`C:\Qt\Tools\mingw1310_64\bin\g++.exe`（`build.bat` 已配置）
- IDE 配置：`.vscode/c_cpp_properties.json` + `compile_commands.json`

### 主程序功能

主菜单：1 新游戏 / 2 读档 / 3 排行榜 / 4 退出

- **Solo**：单人冲分
- **PvP**：双人轮流选子与行棋
- **PvE**：玩家 vs AI（简单/普通）

对局操作：WASD 移动 | 空白格阶段 Q 停止 | P 存档到 `data/save/slot1.sav` | H 帮助

### 核心类职责

| 类 | 职责 |
|----|------|
| `Game` | 对局总控：选子、executeDirection、stopBlankMove、胜负判定、restoreFromSnapshot |
| `Board::trySlide` | 单棋滑动、阻挡、合并、空白格连续移动 |
| `TurnManager` | SelectDirection → BlankSliding → 回合结束 |
| `ScoreBoard` | 基础分 +1、吃子奖励、全歼 +20 |
| `AIStrategy` | 启发式选方向（合并机会、吃子、移动空间） |
| `SaveManager` | `.sav` 分段存档（meta/scores/board/pieces） |
| `RecordManager` | `records.csv` 战绩追加与排行榜 |

### 编码约定

1. **最小改动**：只改与任务相关的代码，匹配现有风格
2. **多棋移动顺序**：固定按 `piece.id()` 升序遍历
3. **棋盘重置**：用 `Board::reset(size)`，不要对 `Board` 赋值
4. **头文件**：`.cpp` 中直接 `#include` 所用类型，不依赖传递包含
5. **不主动 git commit/push**，除非用户明确要求
6. **工作报告**：用 `scripts/gen_weekN_report.py` 生成 Word，勿手写 docx

### 已知注意点

- `Game::checkGameOver`：PvP 下玩家1连续跳过 → 玩家2胜；全歼会触发额外 +20 分
- 存档读档经 `Game::restoreFromSnapshot` + `Board::reset` 恢复
- AI 在 `main.cpp` 的 `runAITurn` 中自动行棋，空白格阶段可能继续移动或停止
- 第 3 周工作报告：`第三周工作报告.docx`

### 第 4 周待办（开题报告计划）

1. **4.1** 大棋盘 15×15 / 20×20 回归测试 → `docs/week4_test_report.md`
2. **4.2** 修复边界 Bug（多子联动、同回合多次吃子奖励等）
3. **4.3** 完善帮助、异常输入、菜单体验
4. **4.4**（选做）Qt / EasyX 图形界面
5. **4.5** 整理实训终稿、README、答辩材料
6. **4.6** 生成 `第四周工作报告.docx`

### 建议的接手指令（直接复制使用）

```
请接手「密阵突围」C++ 实训项目（工作目录：c:\Users\yoimi\迷阵突围）。

背景：
- 第 1～3 周已完成，三种模式可玩，72 项单元测试全通过
- 规则见 密阵突围.docx 与 开题报告.md
- 详细交接说明见 交接prompt.md

当前任务：按开题报告第 4 周计划推进
1. 大棋盘回归测试并写测试报告
2. 修复已知边界 Bug
3. 完善菜单/帮助/异常处理
4. 更新 README 与生成第四周工作报告 Word

请先阅读 交接prompt.md、开题报告.md 第 4 周部分，运行 build.bat 和 mizhen_tests.exe 确认环境，再开始实现。
```

---

*最后更新：第 3 周完成后 | 测试 72/72 通过*
