# 密阵突围（C++ 实训）

基于《最强大脑》「密阵突围」规则的 C++ 策略游戏实现。

## 第 4 周进度（最终版）

- [x] 大棋盘 15×15 / 20×20 回归测试
- [x] 修复吃子奖励重复结算、多子联动边界用例
- [x] 主菜单规则说明、棋盘规格菜单、帮助与异常输入优化
- [x] `build.bat` 自动配置 MinGW PATH
- [x] 测试报告 `docs/week4_test_report.md`
- [x] **88 项单元测试全部通过**

### 快速开始

```powershell
cd 迷阵突围
.\build.bat
.\build\mizhen_app.exe      # 主程序
.\build\mizhen_tests.exe    # 单元测试
```

主菜单：`1` 新游戏 · `2` 读档 · `3` 排行榜 · `4` 规则说明 · `5` 退出

对局中：`W/A/S/D` 移动 · 空白格阶段 `Q` 停止 · `P` 存档 · `H` 操作帮助 · `R` 完整规则

## 第 3 周进度

- [x] 三种模式：单人 / 双人 / 人机
- [x] `AIStrategy` AI 贪心策略（easy / normal）
- [x] `ConfigManager` / `SaveManager` 存档读档
- [x] `RecordManager` 战绩与排行榜
- [x] `ReplayLogger` 对局回放日志
- [x] 主菜单：新游戏、读档、排行榜
- [x] 72 项单元测试全部通过

### 主菜单

```powershell
.\build\mizhen_app.exe
# 1 新游戏  2 读档  3 排行榜  4 退出
# 对局中：WASD 移动，Q 停止空白格，P 存档
```

### 数据文件

| 路径 | 用途 |
|------|------|
| `data/config.ini` | 默认配置 |
| `data/save/*.sav` | 对局存档 |
| `data/records.csv` | 战绩记录 |
| `data/replay/last.log` | 最近对局回放 |

## 第 2 周进度

- [x] `Board::trySlide` 联动移动与阻挡
- [x] `TurnManager` 回合状态机（含空白格阶段）
- [x] `ScoreBoard` 计分与奖励分
- [x] `Game` 主循环 + **单人模式可玩**
- [x] 57 项单元测试全部通过
- [x] 手工测试记录 `docs/week2_manual_tests.md`

## 运行单人游戏

```powershell
.\build.bat
.\build\mizhen_app.exe
```

操作：W/A/S/D 方向，空白格阶段按 Q 停止，H 查看帮助。

## 第 1 周进度

- [x] 用例表：`docs/week1_test_cases.md`
- [x] CMake 工程与目录结构
- [x] 核心类：`Code` / `Cell` / `Piece` / `Board`
- [x] 控制台视图 `ConsoleView` 雏形
- [x] 单元测试 `mizhen_tests`

## 目录结构

```
迷阵突围/
├── CMakeLists.txt
├── docs/
│   └── week1_test_cases.md
├── src/
│   ├── core/          # 领域模型
│   ├── view/          # 控制台界面
│   └── main.cpp       # 演示入口
└── tests/
    └── test_main.cpp  # 单元测试
```

## 构建要求

- C++17 编译器（MSVC 2019+、GCC 9+、Clang 10+）
- CMake 3.16+

### Windows（Visual Studio）

```powershell
cd 迷阵突围
cmake -S . -B build
cmake --build build --config Release
```

### Windows（MinGW，推荐）

```powershell
.\build.bat
```

`build.bat` 已内置 Qt MinGW 路径；若本机路径不同，请修改脚本中的 `GPP` 变量。

## 运行

```powershell
# 演示：合并示例 + 随机棋盘
.\build\Release\mizhen_app.exe    # MSVC
.\build\mizhen_app.exe            # MinGW

# 单元测试
.\build\Release\mizhen_tests.exe
```

测试全部通过时退出码为 0。

## 第 1 周验证要点

合并规则示例：

| 输入 | 结果 |
|------|------|
| A3 + A4 | A7 |
| B9 + B7 | B6 |
| D7 + E7 | D7 |
| A1 + A1 | A1 |
