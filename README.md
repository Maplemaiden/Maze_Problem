# 密阵突围（C++ 实训）

基于《最强大脑》「密阵突围」规则的 C++ 策略游戏实现。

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

### Windows（MinGW）

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
```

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
