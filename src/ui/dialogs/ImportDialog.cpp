#include "ImportDialog.h"
#include "import/CsvImporter.h"

#include <QFileDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>

ImportDialog::ImportDialog(QWidget* parent) : QDialog(parent)
{
    auto* layout      = new QVBoxLayout(this);
    auto* file_layout = new QHBoxLayout();
    auto* btm_layout  = new QHBoxLayout();

    // CSV 格式说明
    auto* helpLabel = new QLabel(
        "CSV 格式（13列）：姓名,学号,班级,星期,开始节次,结束节次,"
        "课程号,课程名,教师,周模式,起始周,结束周,地点\n"
        "第一行必须是表头，UTF-8 编码");
    helpLabel->setStyleSheet("color: #757575; font-size: 12px; padding: 4px; "
                             "background: #FFF3E0; border-radius: 4px;");
    helpLabel->setWordWrap(true);
    layout->addWidget(helpLabel);

    m_filePath    = new QLineEdit();
    m_browseBtn   = new QPushButton("浏览");
    m_startBtn    = new QPushButton("开始导入");
    m_closeBtn    = new QPushButton("关闭");
    m_progressBar = new QProgressBar();
    m_log         = new QTextEdit();

    file_layout->addWidget(m_filePath, 4);
    file_layout->addWidget(m_browseBtn, 1);

    btm_layout->addWidget(m_startBtn);
    btm_layout->addWidget(m_closeBtn);

    layout->addLayout(file_layout);
    layout->addWidget(m_progressBar);
    layout->addWidget(m_log);
    layout->addLayout(btm_layout);

    connect(m_browseBtn, &QPushButton::clicked, this, &ImportDialog::onBrowse);
    connect(m_startBtn, &QPushButton::clicked, this, &ImportDialog::onStartImport);
    connect(m_closeBtn, &QPushButton::clicked, this, &QDialog::reject);
}

void ImportDialog::onBrowse()
{
    QString path = QFileDialog::getOpenFileName(this, "选择CSV", "", "CSV文件(*.csv)");
    if (!path.isEmpty())
        m_filePath->setText(path);
}

void ImportDialog::onStartImport()
{
    if (m_filePath->text().isEmpty())
        return;
    m_startBtn->setEnabled(false);
    auto* csvIn = new CsvImporter(this);

    connect(csvIn, &CsvImporter::progressChanged, this, [this](int current, int total) {
        m_progressBar->setRange(0, total);
        m_progressBar->setValue(current);
    });

    connect(csvIn, &CsvImporter::errorOccurred, this, [this](const QString& message) {
        m_log->append(message);
    });

    connect(csvIn, &CsvImporter::importFinished, this, [this](int studentCount, int courseCount) {
        m_log->append(QString("导入完成：学生%1人 课程%2门").arg(studentCount).arg(courseCount));
        m_startBtn->setEnabled(true);
    });

    csvIn->import(m_filePath->text());
}
