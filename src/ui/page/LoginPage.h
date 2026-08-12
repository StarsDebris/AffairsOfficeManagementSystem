#pragma once
#include <QWidget>

class QLineEdit;
class QPushButton;
class QLabel;

class LoginPage : public QWidget {
    Q_OBJECT
public:
    explicit LoginPage(QWidget* parent = nullptr);
    void reset();

signals:
    void loginSuccess(int userId, const QString& role);

private slots:
    void onLogin();

private:
    QLineEdit* m_usernameEdit;
    QLineEdit* m_passwordEdit;
    QPushButton* m_loginBtn;
    QPushButton* m_exitBtn;
    QLabel* m_errorLabel;
};
