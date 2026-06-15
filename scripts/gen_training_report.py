# -*- coding: utf-8 -*-
"""按《附件 实训报告.doc》格式生成 C++ 实训总报告"""

from datetime import date

from docx import Document
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml.ns import qn
from docx.shared import Cm, Pt

# 可根据实际情况修改
STUDENT_NAME = "郑鹏辰"
STUDENT_ID = "202530904023"
CLASS_NAME = "_________________________"
ADVISOR = "_______________________"
PROJECT_TITLE = "密阵突围（基于《最强大脑》益智挑战）"
REPO_URL = "https://github.com/Maplemaiden/Maze_Problem"


def set_run_font(run, name="宋体", size=12, bold=False):
    run.font.name = name
    run.font.size = Pt(size)
    run.font.bold = bold
    run._element.rPr.rFonts.set(qn("w:eastAsia"), name)


def add_center(doc, text, size=16, bold=True, font="黑体"):
    p = doc.add_paragraph()
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = p.add_run(text)
    set_run_font(run, font, size, bold)


def add_heading(doc, text, level=1):
    p = doc.add_paragraph()
    run = p.add_run(text)
    sizes = {1: 14, 2: 12}
    set_run_font(run, "黑体", sizes.get(level, 12), True)


def add_body(doc, text):
    p = doc.add_paragraph()
    run = p.add_run(text)
    set_run_font(run, "宋体", 12)
    p.paragraph_format.first_line_indent = Cm(0.74)
    p.paragraph_format.line_spacing = 1.5


def add_bullet(doc, text):
    p = doc.add_paragraph(text, style="List Bullet")
    for run in p.runs:
        set_run_font(run, "宋体", 12)


def build_report():
    doc = Document()
    style = doc.styles["Normal"]
    style.font.name = "宋体"
    style.font.size = Pt(12)
    style._element.rPr.rFonts.set(qn("w:eastAsia"), "宋体")

    add_center(doc, "华南理工大学", 18)
    add_center(doc, "C++实训作业报告", 22)
    doc.add_paragraph()

    info_lines = [
        f"设计题目: {PROJECT_TITLE}",
        f"姓名: {STUDENT_NAME}    学号: {STUDENT_ID}",
        f"班级: {CLASS_NAME}",
        f"指导教师: {ADVISOR}",
    ]
    for line in info_lines:
        p = doc.add_paragraph()
        run = p.add_run(line)
        set_run_font(run, "宋体", 12)

    doc.add_paragraph()
    add_center(doc, "设计报告", 16)
    doc.add_paragraph()

    add_heading(doc, "【作品描述】", 1)
    add_body(
        doc,
        "「密阵突围」是一款基于综艺节目《最强大脑》同名益智挑战改编的 C++ 控制台策略游戏。"
        "棋盘上每个格子存放由字母 A–E 与数字 0–9 组成的「代码」（如 A3、B7）。"
        "玩家通过联动移动己方棋子、与中立代码或敌方棋子合并来得分，在回合限制内争取更高分数或击败对手。",
    )
    add_body(doc, "本作品使用 C++17 实现完整的规则引擎与交互程序，主要功能包括：")
    for item in [
        "三种游戏模式：单人冲分（Solo）、双人对战（PvP）、人机对战（PvE）",
        "五档棋盘规格（5×5 至 25×25），规格越大每人可选初始棋子越多",
        "联动移动、空白格连续移动、四类代码合并、吃子与跳过判定",
        "计分系统：合并中立/吃子基础分，单回合吃子奖励与全歼奖励",
        "AI 对手：简单/普通两档贪心启发式策略",
        "数据持久化：配置、存档、战绩排行榜、对局回放日志",
        "主菜单与对局内帮助，支持异常输入提示与 UTF-8 中文显示",
    ]:
        add_bullet(doc, item)
    add_body(
        doc,
        f"项目历时四周完成，自动化测试 88 项全部通过，源代码托管于 {REPO_URL}。",
    )

    add_heading(doc, "【系统设计说明】", 1)

    add_heading(doc, "（1）数据结构说明", 2)
    add_body(doc, "系统采用分层模块化设计，核心数据结构如下：")
    structures = [
        ("Code", "代码值对象，含 letter（A–E）、digit（0–9）；提供随机生成、解析、canMerge、merge 等静态方法"),
        ("Cell", "棋盘单格，类型为 NeutralCode / Empty / Piece，记录中立代码或棋子编号"),
        ("Piece", "玩家棋子，含 id、camp、code、row、col"),
        ("Board", "N×N 棋盘，二维 vector<Cell> 存储；负责随机填盘、trySlide 滑动、盘面渲染"),
        ("Player", "玩家对象，含名称、阵营、棋子列表、连续跳过计数"),
        ("TurnManager", "回合状态机，管理 SelectDirection / BlankSliding 阶段及本回合合并、吃子计数"),
        ("ScoreBoard", "双方得分数组，提供加分与回合奖励结算"),
        ("Game", "对局总控，聚合 Board、Player、ScoreBoard、TurnManager，调度选子、行棋、胜负判定"),
        ("GameSnapshot", "存档快照，序列化棋盘、棋子、分数、回合状态"),
    ]
    for name, desc in structures:
        add_bullet(doc, f"{name}：{desc}")

    add_body(
        doc,
        "棋盘规格通过 Types.h 中 VALID_BOARD_SIZES 与 initialPieceCount() 映射；"
        "方向移动使用 MoveTypes.h 中的 Direction 枚举与 DirectionDelta 偏移量。",
    )

    add_heading(doc, "（2）程序功能说明", 2)

    add_heading(doc, "各模块功能", 3)
    modules = [
        ("M1 主程序与菜单", "main.cpp：主菜单、模式选择、选子流程、对局循环、AI 回合调度"),
        ("M2 棋盘与格子", "Board / Cell：网格维护、边界检测、单棋滑动与合并"),
        ("M3 代码与合并规则", "Code：四类合并判定与字母 mod5 映射"),
        ("M4 棋子与玩家", "Player / Piece：选子、联动移动参与、跳过统计"),
        ("M5 回合控制", "TurnManager / Game：状态机、联动移动顺序（按 id 升序）、回合结束"),
        ("M6 计分", "ScoreBoard：基础分、回合吃子奖励、全歼 +20"),
        ("M7 AI", "AIStrategy：评估各方向合并/吃子潜力，贪心选步"),
        ("M8 数据持久化", "ConfigManager、SaveManager、RecordManager、ReplayLogger"),
        ("M9 界面显示", "ConsoleView：棋盘渲染、菜单、帮助、胜负显示"),
    ]
    for name, desc in modules:
        add_bullet(doc, f"{name}：{desc}")

    add_heading(doc, "算法描述", 3)
    for item in [
        "合并算法：字母相同则数字相加 mod10；数字相同则字母值相加 mod5 后映射为 A–E；完全相同则不变；均不同则拒绝合并",
        "单棋滑动 trySlide：检测首格阻挡→进入空白则沿方向连续滑动至阻挡或越界→空白格阶段禁止合并",
        "联动移动：对当前方棋子按 id 升序依次调用 trySlide，任一棋子合并则立即结束本回合",
        "跳过判定：无合并且仅空白格移动后停止，或无任何可移动方向时记为跳过；连续跳过 2 次触发结束",
        "AI 评估：统计各方向可合并中立格（+3）、可吃敌方（+5）、空格（+1），选最高分方向",
        "存档算法：分段式文本格式 meta/scores/board/pieces，经 GameSnapshot 往返恢复",
    ]:
        add_bullet(doc, item)

    add_heading(doc, "接口说明", 3)
    interfaces = [
        "Game::selectInitialPiece(camp, row, col) — 选取初始棋子",
        "Game::executeDirection(dir) — 执行方向指令（含联动与空白格阶段）",
        "Game::stopBlankMove() — 空白格阶段主动停止",
        "Board::trySlide(piece, dir, allowMerge, camp, players) — 单棋滑动，返回 SlideResult",
        "ScoreBoard::applyRoundBonuses(camp, captures) — 回合吃子奖励结算",
        "SaveManager::save/load — 对局存档与读档",
        "AIStrategy::chooseDirection / shouldStopBlank — AI 决策",
        "ConsoleView::draw / showHelp / showRules — 界面输出",
    ]
    for item in interfaces:
        add_bullet(doc, item)

    add_heading(doc, "关键变量说明", 3)
    variables = [
        ("TurnManager::phase_", "当前回合阶段：SelectDirection 或 BlankSliding"),
        ("TurnManager::capturesThisRound_", "本回合吃子数，用于奖励分结算"),
        ("TurnManager::mergedThisRound_", "本回合是否发生合并，影响跳过判定"),
        ("Game::movedThisTurn_", "本回合是否有棋子移动，用于空白格跳过逻辑"),
        ("SlideResult", "滑动结果：moved、merged、mergedNeutral、capturedEnemy、endedOnBlank"),
        ("GameConfig", "对局配置：模式、棋盘大小、回合上限、AI 难度、随机种子"),
        ("VALID_BOARD_SIZES", "合法棋盘边长数组 {5,10,15,20,25}"),
    ]
    for name, desc in variables:
        add_bullet(doc, f"{name}：{desc}")

    add_heading(doc, "【实现环境】", 1)

    add_heading(doc, "设计平台要求", 2)
    for item in [
        "操作系统：Windows 10/11",
        "开发工具：Visual Studio Code / Cursor IDE",
        "编译器：MinGW-w64 g++ 13.1.0（Qt Tools 或 MSYS2）",
        "构建脚本：build.bat（一键编译）、CMakeLists.txt（可选 CMake 构建）",
        "版本管理：Git + GitHub",
        "文档工具：Python python-docx 生成工作报告",
    ]:
        add_bullet(doc, item)

    add_heading(doc, "运行环境要求", 2)
    for item in [
        "Windows 控制台环境（PowerShell 或 CMD）",
        "无需额外运行时库（已采用 -static 静态链接）",
        "程序目录下 data/ 子目录存放配置、存档、战绩与回放",
        "控制台建议 UTF-8 编码（程序启动时自动 SetConsoleOutputCP(65001)）",
    ]:
        add_bullet(doc, item)

    add_heading(doc, "【设计实现及分析】", 1)
    add_body(doc, "程序按开题报告四周计划分阶段实现，各周主要工作如下：")
    weeks = [
        ("第 1 周", "Code/Cell/Piece/Board 数据结构、合并规则、单元测试框架"),
        ("第 2 周", "trySlide 滑动、TurnManager 状态机、ScoreBoard、单人模式可玩"),
        ("第 3 周", "Solo/PvP/PvE 三模式、AI、存档战绩回放、主菜单"),
        ("第 4 周", "大棋盘回归测试、边界 Bug 修复、帮助菜单优化、终稿整理"),
    ]
    for week, work in weeks:
        add_bullet(doc, f"{week}：{work}")

    add_heading(doc, "程序设计和调试过程出现的问题及解决方法", 2)
    problems = [
        ("合并规则理解偏差", "精读密阵突围.docx 与开题报告，整理 week1 用例表并编写 8 项合并测试用例固化规则"),
        ("多棋联动顺序歧义", "在设计中固定按棋子 id 升序更新棋盘，并补充友方阻挡自动化测试"),
        ("空白格阶段与跳过判定", "用 TurnManager 两阶段状态机区分首步联动与空白格连续移动，finishTurn 统一结算跳过"),
        ("吃子奖励重复累加", "将 applyRoundBonuses 从每次吃子移至 finishTurn 回合结束时一次性结算"),
        ("MinGW DLL 缺失导致 exe 无法运行", "build.bat 配置 PATH，并采用 -static 静态链接消除运行时依赖"),
        ("控制台中文乱码", "新增 ConsoleUtf8.h，启动时设置控制台代码页为 UTF-8"),
        ("PvP 胜负与跳过逻辑", "修正 checkGameOver：玩家1连续跳过判玩家2胜，全歼时附加 +20 奖励"),
        ("存档恢复不完整", "设计 GameSnapshot 与 restoreFromSnapshot，分段读写 .sav 文件"),
    ]
    for prob, sol in problems:
        add_bullet(doc, f"问题：{prob}。解决：{sol}。")

    add_heading(doc, "程序测试方法和数据", 2)
    add_body(doc, "测试采用「自动化单元测试 + 手工场景测试」相结合的方式：")
    for item in [
        "自动化：tests/test_main.cpp，88 项用例覆盖合并、棋盘、滑动、计分、存档、PvP、AI、大棋盘",
        "手工测试：docs/week2_manual_tests.md、week3_manual_tests.md 记录 5×5/10×10 场景",
        "回归测试：docs/week4_test_report.md 记录 15×15/20×20 大棋盘抽样结果",
        "测试结果：88 通过，0 失败；大棋盘联动移动、存档读档与 5×5 行为一致",
    ]:
        add_bullet(doc, item)

    test_data = [
        ("M-01", "A3+A4", "A7", "通过"),
        ("M-03", "D7+E7", "D7", "通过"),
        ("W4-03", "多子联动 id 升序", "各子独立移动", "通过"),
        ("W4-05", "15×15 填盘", "225 格中立", "通过"),
        ("存档往返", "5×5 对局存档再读档", "分数与棋子一致", "通过"),
    ]
    table = doc.add_table(rows=1 + len(test_data), cols=4)
    table.style = "Table Grid"
    for j, h in enumerate(["编号", "测试内容", "期望", "结果"]):
        table.rows[0].cells[j].text = h
    for i, row in enumerate(test_data, 1):
        for j, val in enumerate(row):
            table.rows[i].cells[j].text = val

    add_heading(doc, "【讨论】", 1)

    add_heading(doc, "程序结构评价", 2)
    add_body(
        doc,
        "项目采用分层架构，将规则逻辑（core）、AI（ai）、持久化（io）、界面（view）分离，"
        "Game 类作为门面统一调度。该结构便于单元测试——核心类不依赖控制台 I/O，"
        "tests 可直接测试 Board::trySlide 与 Code::merge 而无需启动完整游戏。"
        "模块间依赖单向，符合开题报告设计，后续扩展 Qt GUI 时只需替换 view 层。",
    )

    add_heading(doc, "时空效率", 2)
    add_body(
        doc,
        "棋盘使用 vector<vector<Cell>> 存储，单次访问 O(1)。"
        "trySlide 沿单一方向滑动，最坏情况遍历一行/列，复杂度 O(N)，N 最大 25，性能充足。"
        "联动移动对己方棋子数 K 依次滑动，复杂度 O(K·N)。"
        "AI 贪心策略仅评估 4 个方向，无深度搜索，响应即时。"
        "存档采用文本格式，读写直观、便于调试，文件体积随棋盘大小线性增长。",
    )

    add_heading(doc, "调试方法", 2)
    for item in [
        "单元测试驱动：每完成一个模块即编写对应用例，build/mizhen_tests.exe 一键回归",
        "Board::render() 文本化输出棋盘，配合固定随机种子复现问题局面",
        "ReplayLogger 记录每步方向到 data/replay/last.log，便于复盘",
        "分层编译：build.bat 分别生成测试程序与主程序，隔离测试与交互逻辑",
    ]:
        add_bullet(doc, item)

    add_heading(doc, "不足与改进方向", 2)
    for item in [
        "未实现悔棋功能（开题报告标为可选）",
        "未实现 Qt/EasyX 图形界面（选做加分项）",
        "AI 为贪心策略，未使用 Minimax 等更强搜索",
        "时间上限配置项已预留但尚未在对局中强制判负",
    ]:
        add_bullet(doc, item)

    add_heading(doc, "工作小结", 1)
    add_body(
        doc,
        f"本次 C++ 实训以「{PROJECT_TITLE}」为题，历时四周完成了从需求分析、"
        "架构设计、编码实现到测试文档的全部工作。本人主要负责规则引擎、回合状态机、"
        "三种对战模式、数据持久化及控制台交互的实现与调试。",
    )
    add_body(
        doc,
        "通过本次实训，加深了对 C++ 面向对象设计、状态机建模、文件 I/O 和软件测试的理解，"
        "体会到将复杂游戏规则形式化为可测试代码需要细致的用例设计与分阶段迭代。"
        "最终程序可稳定编译运行，88 项测试全部通过，具备答辩演示与材料提交条件。",
    )

    add_body(doc, f"撰写日期：{date.today().strftime('%Y年%m月%d日')}")

    output = "实训报告.docx"
    doc.save(output)
    print(f"已生成: {output}")
    print("请核对并填写班级、指导教师等个人信息后提交。")


if __name__ == "__main__":
    build_report()
