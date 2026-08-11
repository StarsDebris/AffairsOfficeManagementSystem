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

### AuditDAO
| 方法 | 返回 | 说明 |
|------|------|------|
| `log(userId, action, table, id, oldVal, newVal)` | bool | 插入审计记录 |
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
| `static isBlank(str)` | 是否空/纯空白 |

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
