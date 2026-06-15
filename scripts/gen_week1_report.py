# -*- coding: utf-8 -*-
"""生成第一周工作报告 Word 文档"""

from datetime import date

from docx import Document
from docx.enum.table import WD_TABLE_ALIGNMENT
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml.ns import qn
from docx.shared import Cm, Pt


def set_run_font(run, name="宋体", size=12, bold=False):
    run.font.name = name
    run.font.size = Pt(size)
    run.font.bold = bold
    run._element.rPr.rFonts.set(qn("w:eastAsia"), name)


def set_cell_font(cell, name="宋体", size=11, bold=False):
    for paragraph in cell.paragraphs:
        for run in paragraph.runs:
            set_run_font(run, name, size, bold)


def add_title(doc, text):
    p = doc.add_paragraph()
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = p.add_run(text)
    set_run_font(run, "黑体", 22, True)


def add_heading(doc, text, level=1):
    p = doc.add_paragraph()
    run = p.add_run(text)
    sizes = {1: 16, 2: 14, 3: 12}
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

    add_title(doc, "密阵突围 C++ 实训项目")
    add_title(doc, "第一周工作报告")
    doc.add_paragraph()

    info_items = [
        ("项目名称", "密阵突围（基于《最强大脑》益智挑战）"),
        ("报告周期", "第 1 周"),
        ("撰写日期", date.today().strftime("%Y年%m月%d日")),
        ("代码仓库", "https://github.com/Maplemaiden/Maze_Problem"),
    ]
    table = doc.add_table(rows=len(info_items), cols=2)
    table.alignment = WD_TABLE_ALIGNMENT.CENTER
    for i, (key, value) in enumerate(info_items):
        table.rows[i].cells[0].text = key
        table.rows[i].cells[1].text = value
        set_cell_font(table.rows[i].cells[0], bold=True)

    doc.add_paragraph()

    add_heading(doc, "一、本周工作概述", 1)
    add_body(
        doc,
        "本周为项目启动阶段，主要任务是精读《密阵突围》游戏规则文档，完成开题报告中的"
        "第一周计划：搭建 C++ 工程框架、实现核心数据结构（Code、Cell、Piece、Board），"
        "编写合并规则单元测试，并实现控制台棋盘显示雏形。截至本周结束，全部计划任务均"
        "已完成，38 项自动化测试全部通过，项目代码已推送至 GitHub 远程仓库。",
    )

    add_heading(doc, "二、计划任务完成情况", 1)
    tasks = [
        ("1.1", "精读规则文档，整理状态机与边界用例清单", "已完成", "docs/week1_test_cases.md"),
        ("1.2", "搭建 C++ 工程与目录规范", "已完成", "CMakeLists.txt、build.bat、分层目录"),
        ("1.3", "实现 Code、Cell、Piece、Board 及随机填盘", "已完成", "src/core/ 共 8 个源文件"),
        ("1.4", "实现 ConsoleView 控制台棋盘打印", "已完成", "可显示随机盘面与图例"),
    ]
    task_table = doc.add_table(rows=1 + len(tasks), cols=4)
    task_table.style = "Table Grid"
    headers = ["序号", "计划任务", "状态", "交付物"]
    for j, header in enumerate(headers):
        task_table.rows[0].cells[j].text = header
        set_cell_font(task_table.rows[0].cells[j], bold=True)
    for i, row in enumerate(tasks, 1):
        for j, value in enumerate(row):
            task_table.rows[i].cells[j].text = value

    add_body(doc, "")
    add_body(
        doc,
        "本周目标达成情况：棋盘与代码合并逻辑正确，已通过测试验证 "
        "A3+A4=A7、B9+B7=B6、D7+E7=D7、A1+A1=A1 等规则示例。",
    )

    add_heading(doc, "三、主要技术工作", 1)

    add_heading(doc, "3.1 工程结构搭建", 2)
    add_body(
        doc,
        "采用 CMake + MinGW 双轨构建方案。项目按分层结构组织：src/core 存放领域模型，"
        "src/view 存放界面层，tests 存放单元测试。同时提供 build.bat 脚本，便于在 "
        "Windows 环境下快速编译。",
    )

    add_heading(doc, "3.2 核心类设计与实现", 2)
    classes = [
        ("Code", "代码值对象，封装字母 A–E 与数字 0–9；实现随机生成、解析、合并判定与计算"),
        ("Cell", "棋盘单格，支持中立代码、空白格、玩家棋子三种状态"),
        ("Piece", "玩家棋子，包含编号、阵营、代码值及坐标"),
        ("Board", "N×N 棋盘，负责边界检测、随机填盘、盘面渲染"),
        ("ConsoleView", "控制台视图，负责棋盘绘制与信息提示"),
        ("Types.h", "公共枚举与棋盘规格校验、初始棋子数映射"),
    ]
    for name, desc in classes:
        add_bullet(doc, f"{name}：{desc}")

    add_heading(doc, "3.3 合并规则实现", 2)
    add_body(doc, "合并规则是游戏核心逻辑。本周实现了文档规定的四种合并类型：")
    for rule in [
        "字母相同、数字不同：数字相加对 10 取余（如 A3+A4=A7）",
        "数字相同、字母不同：字母值相加对 5 取余后映射（如 D7+E7=D7）",
        "字母数字完全相同：合二为一，代码不变（如 A1+A1=A1）",
        "字母数字均不同：不可合并",
    ]:
        add_bullet(doc, rule)

    add_heading(doc, "3.4 单元测试", 2)
    add_body(
        doc,
        "编写 tests/test_main.cpp，覆盖合并规则、代码解析、棋盘边界、随机填盘等 "
        "38 个测试用例。在 MinGW g++ 13.1.0 环境下编译运行，结果：38 通过，0 失败。",
    )

    add_heading(doc, "四、测试验证记录", 1)
    merge_tests = [
        ("M-01", "A3 + A4", "A7", "通过"),
        ("M-02", "B9 + B7", "B6", "通过"),
        ("M-03", "D7 + E7", "D7", "通过"),
        ("M-04", "A1 + A1", "A1", "通过"),
        ("M-05", "A3 + B4", "不可合并", "通过"),
        ("M-06", "A5 + B5", "C5", "通过"),
        ("M-07", "C8 + C2", "C0", "通过"),
        ("M-08", "A4 + D4", "E4", "通过"),
    ]
    test_table = doc.add_table(rows=1 + len(merge_tests), cols=4)
    test_table.style = "Table Grid"
    for j, header in enumerate(["编号", "输入", "期望结果", "状态"]):
        test_table.rows[0].cells[j].text = header
        set_cell_font(test_table.rows[0].cells[j], bold=True)
    for i, row in enumerate(merge_tests, 1):
        for j, value in enumerate(row):
            test_table.rows[i].cells[j].text = value

    add_body(doc, "")
    add_body(
        doc,
        "此外，棋盘规格校验、边界检测、固定种子随机填盘复现、非法尺寸拒绝等测试均通过。",
    )

    add_heading(doc, "五、本周交付物清单", 1)
    for item in [
        "开题报告.md",
        "docs/week1_test_cases.md（用例表）",
        "src/core/ 核心类源码",
        "src/view/ConsoleView 控制台视图",
        "src/main.cpp 演示程序",
        "tests/test_main.cpp 单元测试",
        "CMakeLists.txt、build.bat 构建配置",
        "README.md 项目说明",
        "GitHub 远程仓库（main 分支）",
    ]:
        add_bullet(doc, item)

    add_heading(doc, "六、遇到的问题与解决方法", 1)
    for problem, solution in [
        ("开发环境缺少全局 CMake", "编写 build.bat，直接调用 Qt 自带 MinGW g++ 编译"),
        ("用例 M-08 初始设计错误", "修正为 A4+D4=E4，并同步更新用例表与测试代码"),
        ("规则 docx 无法直接阅读", "解压 docx 提取 XML 文本后完成规则整理"),
    ]:
        add_bullet(doc, f"问题：{problem}。解决：{solution}。")

    add_heading(doc, "七、下周工作计划", 1)
    add_body(doc, "第 2 周将进入核心规则引擎阶段，主要任务包括：")
    for item in [
        "实现 Board::trySlide 单棋滑动与联动移动逻辑",
        "实现 TurnManager 回合状态机（空白格移动、合并结束回合）",
        "实现 ScoreBoard 计分模块",
        "实现 Game 主循环，完成单人模式完整对局",
        "编写 5×5、10×10 手工测试记录",
    ]:
        add_bullet(doc, item)
    add_body(doc, "下周目标：单人模式完整可玩，跳过回合与连续跳过 2 次结束逻辑正确。")

    add_heading(doc, "八、本周总结", 1)
    add_body(
        doc,
        "第一周工作按计划顺利完成。项目已完成从需求分析到基础框架搭建的全部内容，"
        "核心合并规则经单元测试验证正确，控制台已能展示随机生成的棋盘盘面。"
        "代码结构清晰、模块划分合理，为第二周实现移动逻辑与单人可玩版本奠定了良好基础。",
    )

    output = "第一周工作报告.docx"
    doc.save(output)
    print(f"已生成: {output}")


if __name__ == "__main__":
    build_report()
