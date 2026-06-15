# -*- coding: utf-8 -*-
"""生成第三周工作报告 Word 文档"""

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


def set_cell_font(cell, bold=False):
    for paragraph in cell.paragraphs:
        for run in paragraph.runs:
            set_run_font(run, "宋体", 11, bold)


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
    add_title(doc, "第三周工作报告")
    doc.add_paragraph()

    info = [
        ("项目名称", "密阵突围（基于《最强大脑》益智挑战）"),
        ("报告周期", "第 3 周"),
        ("撰写日期", date.today().strftime("%Y年%m月%d日")),
        ("代码仓库", "https://github.com/Maplemaiden/Maze_Problem"),
    ]
    table = doc.add_table(rows=len(info), cols=2)
    table.alignment = WD_TABLE_ALIGNMENT.CENTER
    for i, (k, v) in enumerate(info):
        table.rows[i].cells[0].text = k
        table.rows[i].cells[1].text = v
        set_cell_font(table.rows[i].cells[0], bold=True)

    doc.add_paragraph()

    add_heading(doc, "一、本周工作概述", 1)
    add_body(
        doc,
        "本周在第 2 周单人可玩版本基础上，完成了双人对战、人机对战、数据持久化与"
        "战绩系统。程序现支持 Solo / PvP / PvE 三种模式，可在对局中存档，"
        "从存档恢复后继续游戏，并在对局结束后自动写入战绩与回放日志。"
        "自动化测试 72 项全部通过。",
    )

    add_heading(doc, "二、计划任务完成情况", 1)
    tasks = [
        ("3.1", "双人对战轮流行棋、阵营区分", "已完成", "PvP 模式、* / # 棋子标记"),
        ("3.2", "AIPlayer 贪心策略与难度档位", "已完成", "AIStrategy easy/normal"),
        ("3.3", "ConfigManager、SaveManager 存档读档", "已完成", "data/ 目录与 .sav 格式"),
        ("3.4", "records.csv 战绩与排行榜", "已完成", "RecordManager"),
        ("3.5", "对局 replay 日志（可选）", "已完成", "ReplayLogger → last.log"),
    ]
    t = doc.add_table(rows=1 + len(tasks), cols=4)
    t.style = "Table Grid"
    for j, h in enumerate(["序号", "计划任务", "状态", "交付物"]):
        t.rows[0].cells[j].text = h
        set_cell_font(t.rows[0].cells[j], bold=True)
    for i, row in enumerate(tasks, 1):
        for j, val in enumerate(row):
            t.rows[i].cells[j].text = val

    add_heading(doc, "三、主要技术工作", 1)

    add_heading(doc, "3.1 三种游戏模式", 2)
    for item in [
        "单人模式（Solo）：冲击更高分数，连续跳过 2 次结束",
        "双人对战（PvP）：双方轮流选子与行棋，分数高者胜",
        "人机对战（PvE）：玩家 vs AI，支持简单/普通两档难度",
    ]:
        add_bullet(doc, item)

    add_heading(doc, "3.2 AI 策略模块 AIStrategy", 2)
    add_body(
        doc,
        "采用贪心启发式评估：统计各方向的可合并机会、吃子潜力与移动空间，"
        "选择评分最高的方向。简单难度加入随机选步以降低 AI 水平。"
        "空白格阶段根据是否仍有收益决定继续移动或停止。",
    )

    add_heading(doc, "3.3 数据持久化", 2)
    for item in [
        "ConfigManager：读写 data/config.ini 默认参数",
        "SaveManager：分段式 .sav 存档（meta/scores/board/pieces）",
        "RecordManager：对局结束追加 data/records.csv，支持排行榜查询",
        "ReplayLogger：记录每步方向与空白格停止到 data/replay/last.log",
    ]:
        add_bullet(doc, item)

    add_heading(doc, "3.4 主菜单与交互升级", 2)
    add_body(
        doc,
        "main.cpp 重构为主菜单驱动：新游戏、读取存档、排行榜、退出。"
        "对局中按 P 快速存档。ConsoleView 增加模式菜单、胜负显示与 PvP 图例。",
    )

    add_heading(doc, "3.5 Game 类增强", 2)
    for item in [
        "restoreFromSnapshot：从存档完整恢复局面",
        "修正 PvP 跳过/全歼胜负判定逻辑",
        "集成 ReplayLogger 记录操作",
        "statusText 显示当前行棋方名称",
    ]:
        add_bullet(doc, item)

    add_heading(doc, "四、测试验证", 1)
    add_body(doc, "自动化测试 72 项全部通过，新增包括：")
    for item in [
        "ConfigManager 读写配置",
        "SaveManager 存档读档往返一致性",
        "PvP 双玩家就绪与先手判定",
        "AIStrategy 方向选择",
    ]:
        add_bullet(doc, item)
    add_body(doc, "手工测试见 docs/week3_manual_tests.md。")

    add_heading(doc, "五、遇到的问题与解决", 1)
    for prob, sol in [
        ("PvP 跳过判胜逻辑错误", "玩家1连续跳过判玩家2胜，反之亦然"),
        ("存档需完整恢复棋盘与棋子", "设计 GameSnapshot 与 restoreFromSnapshot"),
        ("main.cpp 缺少 algorithm 头文件", "补充 #include <algorithm> 以使用 std::shuffle"),
    ]:
        add_bullet(doc, f"问题：{prob}。解决：{sol}。")

    add_heading(doc, "六、下周工作计划", 1)
    add_body(doc, "第 4 周（最终周）计划：")
    for item in [
        "全规则回归测试（大棋盘抽样）",
        "修复边界 Bug，完善异常输入处理",
        "完善帮助说明与 README 运行文档",
        "整理实训报告与答辩演示材料",
    ]:
        add_bullet(doc, item)

    add_heading(doc, "七、本周总结", 1)
    add_body(
        doc,
        "第三周目标已达成：三种模式均可开局并结束，存档读档后局面一致，"
        "战绩与回放可正常写入。项目已具备完整的控制台游戏体验与数据持久化能力，"
        "可进入最终联调与文档整理阶段。",
    )

    output = "第三周工作报告.docx"
    doc.save(output)
    print(f"已生成: {output}")


if __name__ == "__main__":
    build_report()
