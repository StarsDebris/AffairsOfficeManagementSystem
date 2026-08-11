#pragma once
#include <QObject>
#include <QString>

/// CSV 课表导入器（继承 QObject 以支持信号槽）
///
/// 职责：将符合 13 列规范的 CSV 文件解析并写入数据库。
/// - 使用四步流程：读文件 → 验证 → 事务逐行写入 → 提交或回滚
/// - 通过三个信号（progressChanged / errorOccurred / importFinished）通知 UI 层
/// - 同一学生的多门课程由 insertOrGetStudent() 复用已有 student_id
///
/// 用法：
///   CsvImporter importer;
///   connect(&importer, &CsvImporter::progressChanged, ...);
///   int count = importer.import("/path/to/file.csv");
///
class CsvImporter : public QObject {
    Q_OBJECT
public:
    explicit CsvImporter(QObject *parent = nullptr);

    /// 导入 CSV 文件到数据库（主入口）
    /// @param csvFilePath 文件的绝对路径
    /// @return 成功导入的数据行数，-1 表示失败（读取失败/验证失败/数据库错误/事务回滚）
    int import(const QString &csvFilePath);

    /// 支持的 CSV 格式（长表格式，13 列）：
    /// 姓名,学号,班级,星期,开始节次,结束节次,课程号,课程名,教师,周模式,起始周,结束周,地点

signals:
    /// 进度更新：current 为当前已处理的数据行数，total 为总数据行数
    void progressChanged(int current, int total);

    /// 单条错误信息（验证失败、数据库写入失败等）
    void errorOccurred(const QString &message);

    /// 导入成功完成
    /// @param studentCount 导入的学生数
    /// @param courseCount  导入的课程数（当前两者相等，一行 = 一门课）
    void importFinished(int studentCount, int courseCount);

private:
    /// 验证 CSV 第一行表头是否与 expectedHeader 完全一致（列名和顺序）
    /// @param header 文件第一行 split(",") 后的 QStringList
    /// @return 13 列且每列名与标准一致时返回 true
    bool validateHeader(const QStringList &header);

    /// 处理 CSV 的一行数据（验证 + 写入）
    /// @param fields 一行数据 split(",") 后的 QStringList，长度应为 13
    /// @param rowNum 当前行号（1-based，用于错误提示）
    /// @return 该行成功写入返回 true，验证失败或插入失败返回 false
    bool processRow(const QStringList &fields, int rowNum);

    /// 查询已有学生或插入新学生（"查询或创建"模式）
    /// - 先按学号查 students 表，存在则直接返回已有 id
    /// - 不存在则构造 Student 对象并插入，返回新 id
    /// @param studentNo 学号（唯一标识）
    /// @param name      姓名
    /// @param className 班级
    /// @param phone     电话（CSV 中无此列，暂传空字符串）
    /// @return 学生 id，失败返回 -1
    int insertOrGetStudent(const QString &studentNo, const QString &name,
                           const QString &className, const QString &phone = "");

    /// 将一行数据构造为 Course 对象并插入 courses 表
    /// @return  -1=错误  0=重复跳过  >0=新增成功
    int insertCourse(int studentId, const QString &courseCode, const QString &courseName,
                     const QString &teacher, int dayOfWeek, int startPeriod, int endPeriod,
                     int weekStart, int weekEnd, const QString &weekPattern,
                      const QString &location);

    int m_totalRows  = 0;  // 总数据行数（不含表头），供 UI 进度条计算百分比
    int m_currentRow = 0;  // 当前正在处理的行号
    int m_dupCount   = 0;  // 重复跳过的行数
};
