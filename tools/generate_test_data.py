#!/usr/bin/env python3
"""生成测试用CSV课表数据"""

import csv
import random
import os

STUDENTS = [
    ("张三", "2024001", "计算机科学1班"),
    ("李四", "2024002", "计算机科学1班"),
    ("王五", "2024003", "软件工程1班"),
    ("赵六", "2024004", "软件工程1班"),
    ("陈七", "2024005", "数据科学1班"),
    ("周八", "2024006", "人工智能1班"),
]

COURSES = [
    "高等数学A", "大学英语III", "数据结构", "线性代数",
    "离散数学", "程序设计", "思政", "体育",
    "操作系统", "计算机网络", "数据库原理", "编译原理",
]

LOCATIONS = [
    "教学楼101", "教学楼203", "实验楼A201", "教学楼105",
    "体育馆", "教学楼302", "教学楼201", "实验楼B101",
]

TEACHERS = ["王教授", "李老师", "张讲师", "陈副教授", "刘老师", "赵教授"]

HEADER = ["姓名", "学号", "班级", "星期", "开始节次", "结束节次", "课程号", "课程名", "教师", "周模式", "起始周", "结束周", "地点"]


def generate_week_pattern(week_start, week_end):
    """生成周模式，约30%概率带跳周（如1-6,8-15）"""
    if random.random() < 0.3 and week_end - week_start > 2:
        skip = random.randint(week_start + 1, week_end - 1)
        return f"{week_start}-{skip-1},{skip+1}-{week_end}"
    return f"{week_start}-{week_end}"


def generate_schedule():
    rows = []
    for name, sid, cls in STUDENTS:
        used_slots = set()
        for _ in range(random.randint(8, 14)):
            day = random.randint(1, 5)
            start = random.choice([1, 3, 5, 7])
            end = start + random.choice([1, 2])
            if end > 12:
                end = start + 1

            slot_key = (day, start, end)
            if slot_key in used_slots:
                continue
            used_slots.add(slot_key)

            week_start = random.randint(1, 4)
            week_end = random.randint(14, 17)
            week_pattern = generate_week_pattern(week_start, week_end)

            rows.append([
                name, sid, cls,
                str(day), str(start), str(end),
                f"{random.randint(2440, 2450)}{random.randint(100, 999)}",
                random.choice(COURSES),
                random.choice(TEACHERS),
                week_pattern,
                str(week_start), str(week_end),
                random.choice(LOCATIONS),
            ])
    return rows


def main():
    rows = generate_schedule()
    output_path = os.path.join(os.path.dirname(__file__), "test_schedule.csv")
    with open(output_path, "w", newline="", encoding="utf-8-sig") as f:
        writer = csv.writer(f)
        writer.writerow(HEADER)
        writer.writerows(rows)
    print(f"Generated {len(rows)} rows → {output_path}")


if __name__ == "__main__":
    main()
