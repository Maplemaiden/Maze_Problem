# -*- coding: utf-8 -*-
"""生成第四周工作报告 Word 文档"""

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
    add_title(doc, "第四周工作报告")
    doc.add_paragraph()

    info = [
        ("项目名称", "密阵突围（基于《最强大脑》益智挑战）"),
        ("报告周期", "第 4 周（最终周）"),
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
        "本周为实训最终周，完成了全规则回归测试、边界 Bug 修复、菜单与帮助体验优化，"
        "并整理测试报告与 README 文档。自动化测试由 72 项增至 88 项，全部通过。"
        "项目已具备可答辩演示的完整控制台版本。",
    )

    add_heading(doc, "二、计划任务完成情况", 1)
    tasks = [
        ("4.1", "大棋盘 15×15/20×20 回归测试", "已完成", "docs/week4_test_report.md"),
        ("4.2", "修复多子联动、吃子奖励边界 Bug", "已完成", "Game::finishTurn 奖励结算"),
        ("4.3", "完善菜单、帮助、异常输入处理", "已完成", "主菜单规则项、棋盘菜单"),
        ("4.4", "Qt/EasyX 图形界面（选做）", "未做", "控制台版为必交成果"),
        ("4.5", "README 与编译运行说明", "已完成", "README.md 第 4 周章节"),
        ("4.6", "第四周工作报告", "已完成", "本报告"),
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

    add_heading(doc, "3.1 边界 Bug 修复", 2)
    for item in [
        "吃子奖励：由每次吃子即时触发改为回合结束时一次性 applyRoundBonuses",
        "多子联动：补充 id 升序移动与友方阻挡自动化用例",
        "构建脚本：build.bat 自动配置 MinGW PATH，解决 DLL 找不到问题",
    ]:
        add_bullet(doc, item)

    add_heading(doc, "3.2 用户体验改进", 2)
    for item in [
        "主菜单新增「规则说明」入口；对局内 H/R 分别显示操作与完整规则",
        "棋盘规格改为 1～5 菜单选择，避免非法边长输入",
        "选子失败、无效指令等提示信息更明确",
        "PvP 玩家名支持含空格输入",
    ]:
        add_bullet(doc, item)

    add_heading(doc, "3.3 大棋盘回归测试", 2)
    add_body(
        doc,
        "对 15×15、20×20 棋盘进行随机填盘、选子开局与 PvE 手工对局验证，"
        "确认大规格下联动移动、存档读档与计分逻辑与 5×5 一致。",
    )

    add_heading(doc, "四、测试验证", 1)
    add_body(doc, "自动化测试 88 项全部通过，新增 16 项第 4 周用例：")
    for item in [
        "吃子奖励一次性结算（3 枚/5 枚）",
        "多子联动移动与友方阻挡",
        "15×15、20×20 大棋盘填盘与选子",
    ]:
        add_bullet(doc, item)
    add_body(doc, "详细记录见 docs/week4_test_report.md。")

    add_heading(doc, "五、遇到的问题与解决", 1)
    for prob, sol in [
        ("吃子奖励可能重复累加", "移至 finishTurn 按回合吃子总数结算一次"),
        ("无 PATH 时 g++ 链接失败", "build.bat 注入 MinGW bin 目录"),
        ("大棋盘非法边长输入", "菜单化棋盘规格选择"),
    ]:
        add_bullet(doc, f"问题：{prob}。解决：{sol}。")

    add_heading(doc, "六、项目总结", 1)
    add_body(
        doc,
        "密阵突围实训项目历时四周，已完成规则引擎、三种对战模式、AI、"
        "存档战绩与最终联调测试。控制台版本功能完整、测试覆盖充分，"
        "满足开题报告全部必交要求，可进行答辩演示与材料提交。",
    )

    output = "第四周工作报告.docx"
    doc.save(output)
    print(f"已生成: {output}")


if __name__ == "__main__":
    build_report()
