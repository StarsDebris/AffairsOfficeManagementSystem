#include "CsvImporter.h"
#include "CsvValidator.h"
#include "database/ConnectionGuard.h"
#include "database/CourseDAO.h"
#include "database/StudentDAO.h"
#include "models/Course.h"
#include "utils/StringUtils.h"

#include <QFile>
#include <QTextStream>

// CSV 标准表头（13 列，顺序必须完全一致）
static const char* expectedHeader[] = {
    "姓名",   "学号", "班级",   "星期",   "开始节次", "结束节次", "课程号",
    "课程名", "教师", "周模式", "起始周", "结束周",   "地点",
};

CsvImporter::CsvImporter(QObject* parent) : QObject(parent) {}

// =================================================================
// import() —— 导入主入口，四步流程
// =================================================================

int CsvImporter::import(const QString& csvFilePath)
{
    // ── 第一步：打开文件并读取全部行 ──────────────
    QFile file(csvFilePath);
    if (!file.open(QFile::ReadOnly | QFile::Text)) {
        emit errorOccurred("无法打开文件: " + csvFilePath);
        return -1;
    }

    QTextStream stream(&file);
    stream.setEncoding(QStringConverter::Utf8);   // 确保中文不乱码

    QList<QStringList> allRows;
    while (!stream.atEnd()) {
        QString line = stream.readLine();
        if (line.trimmed().isEmpty())            // 跳过纯空白行
            continue;
        // 第一行通常是表头：去掉可能带有的 UTF-8 BOM（Excel 导出常见）
        if (allRows.isEmpty())
            line = StringUtils::removeBom(line);
        // 真正的 CSV 解析：支持引号包裹字段、字段内逗号、双引号转义
        allRows.append(StringUtils::splitCsvLine(line));
    }
    file.close();                                 // 读完尽早释放文件句柄

    if (allRows.isEmpty()) {
        emit errorOccurred("文件为空");
        return -1;
    }

    const int totalRows = allRows.size() - 1;     // allRows[0] 是表头，减去后是数据行数
    m_totalRows = totalRows;

    // ── 第二步：验证表头和全局唯一性 ──────────────
    if (!validateHeader(allRows[0])) {
        emit errorOccurred("CSV表头格式不正确");
        return -1;
    }

    CsvValidator validator;
    if (!validator.validateUnique(allRows)) {
        for (const auto& err : validator.errors())
            emit errorOccurred(err);
        return -1;
    }

    // ── 第三步：开启事务，逐行导入 ─────────────────
    // 事务保证：任意一行插入失败，前面已写入的数据全部回滚
    ConnectionGuard guard;
    if (!guard.isValid()) {
        emit errorOccurred("数据库连接失败");
        return -1;
    }

    QSqlDatabase db = guard.db();
    db.transaction();                             // BEGIN TRANSACTION

    int successCount = 0;
    m_dupCount       = 0;
    for (int i = 1; i < allRows.size(); ++i) {    // 从 i=1 开始，i=0 是表头
        m_currentRow = i;
        emit progressChanged(i - 1, totalRows);   // i-1 = 已处理的数据行数

        if (!processRow(allRows[i], i)) {
            db.rollback();                        // 全部撤销，数据库恢复导入前状态
            emit errorOccurred(QString("导入在第%1行中断，已回滚").arg(i));
            return -1;
        }
        ++successCount;
    }

    // ── 第四步：提交事务 ───────────────────────────
    db.commit();                                  // COMMIT，所有写入生效
    emit importFinished(successCount - m_dupCount, successCount - m_dupCount);
    if (m_dupCount > 0)
        emit errorOccurred(QString("跳过 %1 条重复课程").arg(m_dupCount));
    return successCount;
}

// =================================================================
// validateHeader() —— 表头校验
// =================================================================

bool CsvImporter::validateHeader(const QStringList& header)
{
    if (header.size() < 13)                       // 列数不够
        return false;
    for (int col = 0; col <= 12; ++col) {         // 比对 13 列，列名和顺序都要一致
        if (header[col] != expectedHeader[col])
            return false;
    }
    return true;
}

// =================================================================
// processRow() —— 单行处理（验证 + 提取 + 插入）
// =================================================================

bool CsvImporter::processRow(const QStringList& fields, int rowNum)
{
    // 跳过空行（空行不算错误，CSV 末尾常有空行）
    if (fields.isEmpty() || (fields.size() == 1 && fields[0].trimmed().isEmpty()))
        return true;

    // 逐行验证——用 | 而非 || 确保两条验证都执行，一次收集全部错误
    CsvValidator validator;
    if (!validator.validateRequired(fields, rowNum) | !validator.validateNumeric(fields, rowNum)) {
        for (const auto& err : validator.errors())
            emit errorOccurred(err);              // 把每一条错误都发给 UI
        return false;
    }

    // 提取字段（按 CSV 13 列表头位置，索引 0-12）
    QString name        = fields[0];              // 姓名
    QString studentNo   = fields[1];              // 学号
    QString className   = fields[2];              // 班级
    int dayOfWeek       = fields[3].toInt();      // 星期 (1-7)
    int startPeriod     = fields[4].toInt();      // 开始节次 (1-12)
    int endPeriod       = fields[5].toInt();      // 结束节次 (1-12)
    QString courseCode  = fields[6];              // 课程号（可空）
    QString courseName  = fields[7];              // 课程名（可空）
    QString teacher     = fields[8];              // 教师（可空）
    QString weekPattern = fields[9];              // 周模式 "1-6,8-15"
    int weekStart       = fields[10].toInt();     // 起始周 (1-17)
    int weekEnd         = fields[11].toInt();     // 结束周 (1-17)
    QString location    = fields[12];             // 地点（可空）

    // "查询或创建"——同一学生多门课时复用已有 student_id
    int studentId = insertOrGetStudent(studentNo, name, className, /*phone*/ "");
    if (studentId <= 0) {
        emit errorOccurred(QString("第%1行: 无法插入或查找学生").arg(rowNum));
        return false;
    }

    // insertCourse 三态：<0=错误  0=重复跳过  >0=新增成功
    int result = insertCourse(studentId, courseCode, courseName, teacher,
                               dayOfWeek, startPeriod, endPeriod,
                               weekStart, weekEnd, weekPattern, location);
    if (result < 0) {
        emit errorOccurred(QString("第%1行: 课程数据写入失败").arg(rowNum));
        return false;
    }
    if (result == 0) {
        emit errorOccurred(QString("第%1行: 重复课程，已跳过").arg(rowNum));
        ++m_dupCount;
        return true;  // 不是致命错误，继续导入
    }
    return true;
}

// =================================================================
// insertOrGetStudent() —— "查询或创建"模式
// =================================================================

int CsvImporter::insertOrGetStudent(
    const QString& studentNo, const QString& name,
    const QString& className, const QString& phone)
{
    StudentDAO stu;
    Student s = stu.getByStudentNo(studentNo);    // 先按学号查
    if (s.isValid())
        return s.id;                              // 已有 → 直接返回其 id

    // 不存在 → 构造 Student 并插入
    s.studentNo = studentNo;
    s.name      = name;
    s.className = className;
    s.phone     = phone;

    return stu.insert(s);                         // INSERT 返回新 id
}

// =================================================================
// insertCourse() —— 构造 Course 对象并持久化
// =================================================================

int CsvImporter::insertCourse(
    int studentId, const QString& courseCode, const QString& courseName,
    const QString& teacher, int dayOfWeek, int startPeriod, int endPeriod,
    int weekStart, int weekEnd, const QString& weekPattern, const QString& location)
{
    Course c;
    c.studentId   = studentId;
    c.courseCode  = courseCode;
    c.courseName  = courseName;
    c.teacher     = teacher;
    c.dayOfWeek   = dayOfWeek;
    c.startPeriod = startPeriod;
    c.endPeriod   = endPeriod;
    c.weekStart   = weekStart;
    c.weekEnd     = weekEnd;
    c.weekPattern = weekPattern;
    c.location    = location;

    CourseDAO courseDao;
    return courseDao.insert(c);  // -1=错误  0=重复  >0=新增
}
