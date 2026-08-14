# 架构设计文档

## 整体架构

```
┌─────────────────────────────────────────────────┐
│              UI 层 (Qt Widgets)                  │
│  MainWindow → LoginPage / SchedulerView /        │
│  Panels / Dialogs / UserProfilePage / SettingsPage│
├─────────────────────────────────────────────────┤
│              业务逻辑层                           │
│  CsvImporter / ExportManager / Validators        │
├─────────────────────────────────────────────────┤
│            数据访问层 (DAO)                       │
│  StudentDAO / CourseDAO / AssignmentDAO /        │
│  DutySlotDAO / AuditDAO / UserDAO                │
├─────────────────────────────────────────────────┤
│         数据库连接池 (ConnectionPool)             │
│              ConnectionGuard (RAII)               │
├─────────────────────────────────────────────────┤
│               MySQL 8.4                          │
└─────────────────────────────────────────────────┘
```

## 设计模式

| 模式 | 应用 |
|------|------|
| **DAO** | 每张表对应一个 DAO 类，封装 CRUD |
| **连接池 + RAII** | ConnectionPool 管理连接复用，ConnectionGuard 自动获取/归还 |
| **门面模式** | ExportManager 调度 PdfExporter/ExcelExporter |
| **观察者** | Qt 信号槽机制通知 UI 刷新 |
| **乐观锁** | duty_assignments.version 字段 |
| **MVD** | QAbstractTableModel + QTableView 分离数据与视图 |
| **单例** | ThemeManager::instance() 全局唯一主题管理器 |
| **设计令牌** | template.qss 模板 + 令牌字典，运行时 replace 渲染后 setStyleSheet |

## 主题与样式（设计令牌）

QSS 没有变量，本项目用「模板 + 令牌字典 + 运行时渲染」实现统一样式与主题切换：

1. `resources/styles/template.qss`：样式模板，值用 `@token@` 占位
2. `ThemeManager`（`src/ui/theme/`）：持有 light/dark 令牌字典，`render()` 逐个
   `replace("@token@", 值)`，`applyTheme()` 调 `qApp->setStyleSheet()` 全量生效
3. C++ 只给控件打语义标签（`setObjectName` / `setProperty`），外观全部由 QSS 决定

现状：阶段一完成浅色主题 + 模板渲染管线；深色/跟随系统与 `config.ini` 持久化在阶段四。

## 页面导航 (QStackedWidget)

| 索引 | 页面 | 说明 |
|------|------|------|
| 0 | LoginPage | 双栏登录页（左蓝品牌 + 右白表单） |
| 1 | HomePage | 双栏首页（左品牌 + 右功能入口） |
| 2 | SchedulerView | 排班工作区（MVD 表格 + 面板） |
| 3 | UserProfilePage | 用户信息 + 修改密码（动态创建） |
| 4 | SettingsPage | 系统设置（默认导出路径 + 审计日志清理） |
| 5 | UserManagementPage | 用户管理（添加 / 编辑用户） |

## 核心流程

### CSV 导入
1. 用户选择 CSV 文件（13 列）
2. CsvValidator 校验表头 + 数值范围
3. CsvImporter 开启事务 → 逐行 processRow
4. insertOrGetStudent（先查后插）+ insertCourse（INSERT IGNORE）
5. 重复行自动跳过并计数
6. commit → emit importFinished

### 值班安排
1. 单击格子 → 右侧空闲列表 + 底部详情
2. 双击空闲格子 → SlotDetailDialog 弹出
3. 选学生确定 → AssignmentDAO::assign → 刷新
4. 右键已排班格子 → 重新分配 / 删除分配
5. 已排班格子双击不响应（锁定）

### 报表导出
1. 用户选周 + 格式（PDF/CSV）
2. ExportManager 分发到 PdfExporter 或 ExcelExporter
3. PDF：QPrinter + QPainter 画 6 行 × 7 列表格
4. CSV：QFile + QTextStream 写 UTF-8 BOM

## 文件功能清单

### 数据库层 (`src/database/`)
| 文件 | 功能 |
|------|------|
| `ConnectionPool` | MySQL 连接池单例，QQueue 管理连接名，QMutexLocker 线程安全 |
| `ConnectionGuard` | RAII 连接守卫，构造获取/析构归还 |
| `StudentDAO` | 学生 CRUD + 软删除，INSERT IGNORE 防重复 |
| `CourseDAO` | 课程 CRUD + findFreeStudents 空闲查询，INSERT IGNORE |
| `DutySlotDAO` | 值班时段 CRUD + 锁定/解锁 |
| `AssignmentDAO` | 值班分配 + ON DUPLICATE KEY UPDATE + 乐观锁 |
| `AuditDAO` | 操作审计日志 + 计数 + 按时间清理 |
| `UserDAO` | 登录验证 / 新增用户 / 改密码 / 列出全部用户 |
| `qsql_mysql_driver` | Qt MySQL 驱动源码（嵌入项目，registerSqlDriver） |

### UI 层 (`src/ui/`)
| 文件 | 功能 |
|------|------|
| `theme/ThemeManager` | 设计令牌字典 + QSS 模板渲染 + applyTheme() 全局换肤 |
| `MainWindow` | QStackedWidget 6 页导航 + 工具栏 + 信号连接 |
| `LoginPage` | 双栏登录页（QGraphicsDropShadowEffect 卡片阴影） |
| `SchedulerView` | 排班工作区：MVD + StudentPanel + DetailPanel + 右键菜单 |
| `UserProfilePage` | 修改密码（SHA256 验证 + UPDATE） |
| `SettingsPage` | 默认导出路径 + 审计日志清理（保留天数） |
| `UserManagementPage` | 用户列表 + 添加/编辑用户 |
| `widgets/DutyScheduleModel` | MVD 数据模型，m_cells[12][7] |
| `widgets/WeekNavigator` | 周切换控件，QSpinBox 1-17 |
| `panels/StudentPanel` | 空闲学生列表 + 添加学生按钮（QFrame 基类） |
| `panels/DetailPanel` | 详情面板，HTML 左右分区（QFrame 基类） |
| `dialogs/SlotDetailDialog` | 排班选人弹窗 |
| `dialogs/StudentEditDialog` | 学生新增/编辑表单 |
| `dialogs/ImportDialog` | CSV 导入：路径选择 + 进度条 + 日志 |
| `dialogs/ExportDialog` | 导出：周数 + 格式 + 目录选择 |
| `dialogs/UserEditDialog` | 用户添加/编辑表单（支持两种模式） |

### 导出层 (`src/export/`)
| 文件 | 功能 |
|------|------|
| `PdfExporter` | QPrinter + QPainter 画 PDF 排班表（6 行 × 7 列） |
| `ExcelExporter` | CSV 格式排班表（UTF-8 BOM） |
| `ExportManager` | 门面模式调度器 |

### 导入层 (`src/import/`)
| 文件 | 功能 |
|------|------|
| `CsvImporter` | 四步导入流程 + 事务 + 重复检测 |
| `CsvValidator` | 必填/数值/唯一性校验 |

### 工具层 (`src/utils/`)
| 文件 | 功能 |
|------|------|
| `Constants.h` | DB 参数、颜色、节次名称/时间、配色 |
| `DbConfig` | 从 config.ini 读数据库连接参数（缺省回退） |
| `PasswordUtils` | SHA256 哈希统一入口 |
| `DateUtils` | parseWeekPattern / hasWeek / formatWeekPattern |
| `StringUtils` | trim / removeBom / splitCsvLine（引号解析）/ isBlank |
| `FileUtils` | exists / readAll |

### 测试层 (`tests/`)
| 文件 | 覆盖 |
|------|------|
| `test_connection_pool` | 连接获取/复用/8 线程并发借还 |
| `test_dao` | 学生/用户 CRUD、审计计数、课程插入 |
| `test_optimistic_lock` | 两线程同 version 并发更新，断言一成一败 |

## 数据库表 (6 张)
| 表 | 行数 | 关键字段 |
|------|------|---------|
| users | 1+（程序内添加） | username, password(SHA256), role |
| students | 4+ | student_no(UNIQUE), name, class_name |
| courses | 按导入 | student_id(FK), UNIQUE(student_id,day,start,end,week_start,week_end) |
| duty_slots | 714 | UNIQUE(week_num,day,start_period,end_period) |
| duty_assignments | 按操作 | duty_slot_id(FK) UNIQUE, student_id(FK), version(乐观锁) |
| audit_log | 按操作 | user_id, action, table_name, record_id, old_value(TEXT), new_value(TEXT) |
