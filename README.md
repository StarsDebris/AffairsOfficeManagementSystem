# 学生工作办公室管理系统

> Student Affairs Office Duty Management System

基于 **C++17 / Qt 6.10 / MySQL 8.4** 的桌面端值班排班系统。
导入课表（CSV）→ 17 周 × 7 天 × 6 时段排班 → 导出 PDF/CSV 整学期排班表。
支持多用户同时操作（乐观锁防冲突 + 操作审计）。
UI 样式采用**设计令牌体系**（`resources/styles/template.qss` + `ThemeManager`）：
颜色/字号/间距集中为令牌，运行时渲染替换，改一个令牌全项目变色（当前浅色，深色/跟随系统规划中）。

---

## 技术栈

| 层级 | 技术 |
|------|------|
| 语言 | C++17 |
| UI | Qt 6.10+（Widgets / Sql / PrintSupport / Svg / Test） |
| 数据库 | MySQL 8.4 |
| 构建 | CMake 3.16+ / Ninja |
| 测试 | QTest（连接池 / DAO / 乐观锁） |

---

## 快速开始

### 1. 克隆项目

```bash
git clone <仓库地址>
cd StudentAffairsOfficeManagementSystem
```

### 2. 配置本机 SDK 路径

复制 `local_paths.cmake.example` 为 `local_paths.cmake`，改成自己的路径：

```cmake
set(ENV{QT_DIR} "C:/path/to/Qt/6.10.3/mingw_64")
set(ENV{MYSQL_DIR} "C:/path/to/mysql-server")
```

`local_paths.cmake` 已被 `.gitignore` 忽略，不会提交。也可以改用环境变量
`QT_DIR` / `MYSQL_DIR`，两者都不设置时 CMake 会报错提示。

### 3. 配置数据库连接

复制 `src/utils/Constants.h.example` 为 `src/utils/Constants.h`，修改连接参数：

```cpp
constexpr auto DB_HOST     = "localhost";
constexpr auto DB_PASSWORD = "your_password"; // 改成自己的 MySQL 密码
```

`Constants.h` 已被 `.gitignore` 忽略，不会提交。

### 4. 初始化数据库

```bash
mysql -u root -p < sql/01_create_database.sql
mysql -u root -p < sql/02_create_tables.sql
mysql -u root -p < sql/03_init_data.sql
```

> 已有旧版本数据库时，执行 `sql/05_fix_unique_assign.sql` 升级唯一约束。

### 5. 编译运行

```bash
mkdir build && cd build
cmake ..
ninja
./DutyScheduler
```

---

## 多用户并发说明

系统面向一个办公室内多人同时排班，采用 **乐观锁** 防止互相覆盖：

- `duty_assignments.version` 字段记录分配版本号
- 重新分配时携带读取时的版本号执行 `UPDATE ... WHERE id=? AND version=?`
- 版本不匹配（他人已修改）时提示"操作冲突"，刷新后重试
- 数据库唯一约束 `UNIQUE(duty_slot_id)` 保证一个时段只能分配一个人
- 所有增删改操作写入 `audit_log` 审计表

---

## 使用流程

1. **登录** — 默认 `admin / 123456`（SHA256 哈希存储）
2. **导入课表** — 首页"数据导入"→ 选 CSV（13 列）→ 开始导入
3. **排班** — 首页"排班管理"→ 双击空格子 → 选学生 → 确定
4. **改/删** — 右键已排班格子 → 重新分配 / 删除分配
5. **导出** — 首页"报表导出"→ 选周数 + 格式（PDF/CSV）→ 导出
6. **用户管理** — 首页"用户管理"→ 添加 / 编辑用户（账号由管理员创建）
7. **用户/设置** — 工具栏右上"用户"改密码，右下"设置"配导出路径 + 清理审计日志

### CSV 格式（13 列）

```
姓名,学号,班级,星期,开始节次,结束节次,课程号,课程名,教师,周模式,起始周,结束周,地点
```

示例：`张三,2024001,计算机科学1班,1,1,2,CS101,高等数学A,王教授,1-6,8-15,1,17,教学楼101`

详情见 [docs/reference/csv_format.md](docs/reference/csv_format.md)

---

## 项目结构

```
src/
├── main.cpp              # 入口（注册 MySQL 驱动）
├── app/                  # 全局初始化（应用主题）
├── database/             # 连接池 + 6 个 DAO + MySQL 驱动
├── models/               # 5 个实体类
├── import/               # CSV 导入 + 校验（支持引号解析）
├── export/               # PDF + CSV 导出
├── ui/
│   ├── theme/            # ThemeManager：设计令牌 + QSS 模板渲染
│   ├── MainWindow        # 页面导航 + 信号中转
│   ├── SchedulerView     # MVD 排班工作区
│   ├── page/             # LoginPage / SettingsPage / UserManagementPage / UserProfilePage
│   ├── panels/           # StudentPanel + DetailPanel
│   ├── widgets/          # DutyScheduleModel + WeekNavigator
│   └── dialogs/          # 5 个对话框（含 UserEditDialog）
└── utils/                # DbConfig + PasswordUtils + DateUtils + StringUtils + FileUtils
tests/                    # QTest：连接池 / DAO / 乐观锁
```

---

## 数据库（6 张表）

| 表 | 说明 | 关键约束 |
|------|------|---------|
| users | 系统用户，密码 SHA256 | username UNIQUE |
| students | 学生信息 | student_no UNIQUE |
| courses | 课程表 | UNIQUE(student_id, day, start, end, week_start, week_end) |
| duty_slots | 714 条值班时段 | UNIQUE(week_num, day, start, end) |
| duty_assignments | 值班分配 + 乐观锁 | UNIQUE(duty_slot_id) |
| audit_log | 操作审计 | idx_time |

---

## 文档

| 目录 | 内容 |
|------|------|
| `docs/project/` | 用户操作手册 |
| `docs/reference/` | 架构设计、API 参考、CSV 格式 |
| `docs/deployment/` | 部署手册、脚本说明 |

> 个人开发记录、学习计划等本地文档放在 `docs/local/`，不会提交到仓库。

---

## 许可证

MIT License
