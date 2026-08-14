# API 参考

## 连接池

### ConnectionPool
| 方法 | 返回 | 说明 |
|------|------|------|
| `static instance()` | `ConnectionPool*` | 单例入口（线程安全） |
| `getConnection()` | `QSqlDatabase` | 池不空取池，池空新建（不超 max） |
| `releaseConnection(db)` | void | 归还连接到池 |
| `closeAll()` | void | 关闭所有连接 |
| `activeConnections()` | int | 当前活跃连接数 |

### ConnectionGuard (RAII)
| 方法 | 说明 |
|------|------|
| `ConnectionGuard()` | 构造时从池取连接 |
| `~ConnectionGuard()` | 析构时归还连接 |
| `db()` | 返回 `QSqlDatabase&` |
| `isValid()` | 连接是否有效 |

## 主题与样式（ThemeManager）

### ThemeManager（单例）
| 方法 | 返回 | 说明 |
|------|------|------|
| `static instance()` | `ThemeManager&` | 单例入口（函数内 static，线程安全） |
| `applyTheme(mode)` | void | 按模式选令牌字典 → 渲染模板 → `qApp->setStyleSheet()` 全局生效 |
| `mode()` | `ThemeMode` | 当前主题模式（Light / Dark / System） |
| `static color(token)` | `QString` | 按令牌取色（HTML 富文本 / PDF / 自绘用） |
| `static restyle(widget)` | void | 动态属性修改后强制控件重算样式（unpolish → polish → update） |

> 令牌三处契约：模板 `@token@` ↔ `lightTokens()` ↔ `darkTokens()`，键必须逐字符一致。

## 数据访问层

### StudentDAO
| 方法 | 返回 | 说明 |
|------|------|------|
| `getAll()` | `QList<Student>` | 全部活跃学生 |
| `getById(id)` | `Student` | 按主键查 |
| `getByStudentNo(no)` | `Student` | 按学号查 |
| `insert(Student)` | int | 新增，返回 id（-1=失败） |
| `update(Student)` | bool | 更新 |
| `remove(id)` | bool | 软删除（SET is_active=0） |

### CourseDAO
| 方法 | 返回 | 说明 |
|------|------|------|
| `getByStudent(studentId)` | `QList<Course>` | 某学生所有课 |
| `getByStudentAndWeek(studentId, week)` | `QList<Course>` | 某学生某周课程 |
| `getBySlot(day, start, end, week)` | `QList<Course>` | 时间重叠的课程 |
| `findFreeStudents(day, start, end, week)` | `QList<int>` | 该时段空闲学生 ID 列表 |
| `insert(Course)` | int | 新增，返回 id |
| `update(Course)` | bool | 更新 |
| `remove(id)` | bool | 删除 |

### DutySlotDAO
| 方法 | 返回 | 说明 |
|------|------|------|
| `getByWeek(weekNum)` | `QList<DutySlot>` | 某周全部时段 |
| `getById(id)` | `DutySlot` | 按主键查 |
| `insert(DutySlot)` | int | 新增 |
| `update(DutySlot)` | bool | 更新 |
| `remove(id)` | bool | 删除 |
| `lockSlot(id)` | bool | 锁定时段 |
| `unlockSlot(id)` | bool | 解锁时段 |

### AssignmentDAO
| 方法 | 返回 | 说明 |
|------|------|------|
| `getBySlot(dutySlotId)` | `QList<Assignment>` | 某时段分配（JOIN students） |
| `getByWeek(weekNum)` | `QList<Assignment>` | 某周全部分配 |
| `assign(slotId, studentId, userId)` | bool | 分配（ON DUPLICATE KEY UPDATE） |
| `reassign(id, newStudentId, version)` | bool | 换人（乐观锁，0 行=冲突） |
| `remove(id)` | bool | 删除分配 |

### UserDAO
| 方法 | 返回 | 说明 |
|------|------|------|
| `getByCredentials(username, passwordHash)` | `User` | 用户名+哈希验证 |
| `insert(username, passwordHash, role)` | int | 新增用户，返回 id（-1=失败/重名） |
| `verifyPassword(id, passwordHash)` | bool | 校验用户密码 |
| `updatePassword(id, passwordHash)` | bool | 修改密码 |
| `all()` | `QVector<User>` | 全部用户 |

### AuditDAO
| 方法 | 返回 | 说明 |
|------|------|------|
| `log(userId, action, table, id, oldVal, newVal)` | bool | 插入审计记录 |
| `count()` | int | 日志总数 |
| `cleanupBefore(cutoff)` | int | 删除早于 cutoff 的日志，返回条数 |
| `getRecent(limit)` | `QList<QPair<QDateTime,QString>>` | 最近 N 条日志 |

## 导入导出

### CsvImporter
| 方法 | 说明 |
|------|------|
| `import(csvFilePath)` → int | 主入口，返回成功行数，-1=失败 |

| 信号 | 参数 |
|------|------|
| `progressChanged(int current, int total)` | 进度 |
| `errorOccurred(const QString&)` | 错误/警告 |
| `importFinished(int students, int courses)` | 完成 |

### CsvValidator
| 方法 | 说明 |
|------|------|
| `validateRequired(row, rowNum)` | 必填检查 |
| `validateNumeric(row, rowNum)` | 数值范围检查 |
| `validateUnique(allRows)` | 整行重复检查 |
| `errors()` | 返回 `QList<QString>` 错误列表 |

### PdfExporter
| 方法 | 返回 | 说明 |
|------|------|------|
| `static exportWeek(weekNum, filePath)` | bool | 导出 6 行 × 7 列 PDF |

### ExcelExporter
| 方法 | 返回 | 说明 |
|------|------|------|
| `static exportWeek(weekNum, filePath)` | bool | 导出 UTF-8 BOM CSV |

### ExportManager
| 枚举 | 值 |
|------|------|
| `Format::Pdf` | PDF 格式 |
| `Format::Csv` | CSV 格式 |

| 方法 | 说明 |
|------|------|
| `static exportWeek(weekNum, format, path)` | 统一导出入口 |

## 工具类

### StringUtils
| 方法 | 说明 |
|------|------|
| `static trim(str)` | 去首尾空格 |
| `static removeBom(str)` | 去 UTF-8 BOM |
| `static unescapeCsv(field)` | 去引号 + `""` → `"` |
| `static splitCsvLine(line)` | 解析一行 CSV：引号包裹/字段内逗号/双引号转义 |
| `static isBlank(str)` | 是否空/纯空白 |

### DbConfig
| 方法 | 说明 |
|------|------|
| `static iniPath()` | config.ini 路径（exe 同目录） |
| `static host()/port()/database()/user()/password()` | 读配置，缺省回退 Constants |

### PasswordUtils
| 方法 | 说明 |
|------|------|
| `static hash(plain)` | SHA256 十六进制小写（与库中存储一致） |

### FileUtils
| 方法 | 说明 |
|------|------|
| `static exists(path)` | 文件是否存在 |
| `static readAll(path)` | 读取全部内容（UTF-8） |

### DateUtils
| 方法 | 说明 |
|------|------|
| `static parseWeekPattern(pattern)` | `"1-6,8-15"` → QSet\<int\> |
| `static hasWeek(pattern, week)` | 某周是否在范围内 |
| `static formatWeekPattern(weeks)` | QSet → 字符串 |

### Constants (namespace)
| 分类 | 内容 |
|------|------|
| 数据库 | `DB_HOST`, `DB_PORT`, `DB_NAME`, `DB_USER`, `DB_PASSWORD` |
| 学期 | `TOTAL_WEEKS=17`, `DAYS_PER_WEEK=7`, `MAX_PERIODS=12` |
| 颜色 | `COLOR_CELL_FREE`, `COLOR_CELL_ASSIGNED`, `COLOR_CELL_LOCKED` 等 |
| 名称 | `WEEKDAY_NAMES[8]`, `PERIOD_NAMES[13]`, `PERIOD_GROUPS[13]`, `PERIOD_START_MINUTES[13]` |

## 测试（QTest）

| 测试类 | 用例 | 验证点 |
|--------|------|--------|
| `TestConnectionPool` | testGetConnection | 连接有效 + 可查询 |
| | testConnectionReuse | RAII 归还后可复用 |
| | testConcurrentBorrow | 8 线程并发借还全部成功 |
| `TestDao` | testStudentCrud | 学生增删改查 + 软删除 |
| | testUserCrud | 用户插入/验密/改密/重名失败 |
| | testAuditCount | 日志计数 +1 |
| | testCourseInsert | 课程插入与查询 |
| `TestOptimisticLock` | testReassignVersionConflict | 两线程同 version 并发，一成一败 |

运行：`cd build && ctest`（需先初始化数据库）
