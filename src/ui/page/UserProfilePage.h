#pragma once
#include <QWidget>

class QLineEdit;
class QPushButton;
class QLabel;

class UserProfilePage : public QWidget {
    Q_OBJECT
public:
    explicit UserProfilePage(int userId, QWidget* parent = nullptr);

signals:
    void backRequested();
    void logoutRequested();

private slots:
    void onChangePassword();

private:
    void showMessage(const QString& text_ok, const QString& text_wrong, bool ok);

    int m_userId;
    QLabel* m_usernameLabel;
    QLineEdit* m_oldPwd;
    QLineEdit* m_newPwd;
    QLineEdit* m_confirmPwd;
    QLabel* m_statusLabel;
};
