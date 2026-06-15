# -*- coding: utf-8 -*-
"""生成第二周工作报告 Word 文档"""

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
    add_title(doc, "第二周工作报告")
    doc.add_paragraph()

    info = [
        ("项目名称", "密阵突围（基于《最强大脑》益智挑战）"),
        ("报告周期", "第 2 周"),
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
        "本周在第 1 周数据结构基础上，完成了核心规则引擎与单人可玩版本。"
        "主要实现了联动移动、空白格连续移动、回合状态机、计分模块及 Game 主循环。"
        "程序可通过控制台完成从选子、移动、合并、跳过判定到游戏结束的完整单人流程。"
        "自动化单元测试 57 项全部通过。",
    )

    add_heading(doc, "二、计划任务完成情况", 1)
    tasks = [
        ("2.1", "联动移动、单棋滑动、阻挡与越界", "已完成", "Board::trySlide、canPieceMove"),
        ("2.2", "空白格移动与 TurnManager 状态机", "已完成", "BlankSliding 阶段、Q 键停止"),
        ("2.3", "吃子、中立合并、ScoreBoard", "已完成", "基础分与回合奖励分逻辑"),
        ("2.4", "Game 主循环与单人可玩", "已完成", "mizhen_app 单人模式"),
        ("2.5", "5×5、10×10 手工测试", "已完成", "docs/week2_manual_tests.md"),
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

    add_heading(doc, "3.1 Board 移动引擎", 2)
    add_body(
        doc,
        "扩展 Board 类，实现 trySlide 单棋滑动：支持越界判定、友方棋子阻挡、"
        "不可合并格阻挡、沿空白格连续滑动、与中立/敌方代码合并。"
        "联动移动按棋子 id 升序依次执行，保证多棋同时移动时棋盘状态一致。",
    )

    add_heading(doc, "3.2 回合状态机 TurnManager", 2)
    for item in [
        "SelectDirection：玩家选择方向，所有己方棋子联动移动",
        "BlankSliding：移动后进入空白格阶段，可继续方向移动或 Q 停止",
        "合并触发后立即结束回合，并更新计分",
        "无合并且停止/无法移动时记为跳过回合",
    ]:
        add_bullet(doc, item)

    add_heading(doc, "3.3 计分模块 ScoreBoard", 2)
    for item in [
        "合并中立代码：+1 分",
        "吃掉对方棋子：+1 分（逻辑已实现，第 3 周对战模式可测）",
        "单回合吃 3 枚：额外 +5；吃 5 枚：额外 +10；全歼：+20",
    ]:
        add_bullet(doc, item)

    add_heading(doc, "3.4 Game 类与单人模式", 2)
    add_body(
        doc,
        "Game 类整合 Board、Player、ScoreBoard、TurnManager，提供 selectInitialPiece、"
        "executeDirection、stopBlankMove 等接口。main.cpp 实现控制台单人流程："
        "选择棋盘规格 → 选子 → 循环输入 WASD/Q → 结算得分。",
    )

    add_heading(doc, "3.5 新增源文件", 2)
    for f in [
        "src/core/MoveTypes.h — 方向、回合阶段、SlideResult",
        "src/core/GameConfig.h — 对局配置",
        "src/core/ScoreBoard.h/cpp — 计分",
        "src/core/TurnManager.h/cpp — 回合状态",
        "src/core/Player.h/cpp — 玩家与选子",
        "src/core/Game.h/cpp — 对局总控",
    ]:
        add_bullet(doc, f)

    add_heading(doc, "四、测试验证", 1)
    add_body(doc, "自动化测试（mizhen_tests.exe）：57 项全部通过。新增测试包括：")
    for item in [
        "滑动合并中立代码（A4+A3→A7）",
        "不可合并阻挡",
        "空白格滑动与停在障碍前",
        "ScoreBoard 奖励分计算",
        "连续跳过 2 回合游戏结束",
    ]:
        add_bullet(doc, item)
    add_body(doc, "手工测试记录见 docs/week2_manual_tests.md，覆盖 5×5 与 10×10 场景。")

    add_heading(doc, "五、遇到的问题与解决", 1)
    for prob, sol in [
        ("performMerge 坐标更新顺序错误", "先 setEmpty 再 setPosition，避免棋子回到原点"),
        ("多棋遍历需要可变 pieces 引用", "Player 增加非 const pieces() 访问器"),
        ("跳过回合判定与空白格阶段关系复杂", "在 Game::finishTurn 中统一判定跳过逻辑"),
    ]:
        add_bullet(doc, f"问题：{prob}。解决：{sol}。")

    add_heading(doc, "六、下周工作计划", 1)
    add_body(doc, "第 3 周计划：")
    for item in [
        "实现双人对战（PvP）轮流行棋",
        "实现 AI 对手（PvE）与难度档位",
        "实现存档/读档与战绩 records.csv",
        "可选：对局回放日志",
    ]:
        add_bullet(doc, item)

    add_heading(doc, "七、本周总结", 1)
    add_body(
        doc,
        "第二周目标已达成：单人模式从零到结算可完整运行，移动、合并、跳过与"
        "连续跳过结束逻辑均经测试验证。项目由“静态数据结构”升级为“可玩游戏原型”，"
        "为第 3 周双人对战与 AI 打下基础。",
    )

    output = "第二周工作报告.docx"
    doc.save(output)
    print(f"已生成: {output}")


if __name__ == "__main__":
    build_report()
