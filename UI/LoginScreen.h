#ifndef LOGINSCEEN_H
#define LOGINSCEEN_H

#include <QMainWindow>
class QLineEdit;
class User;

class LoginScreen : public QMainWindow {
    Q_OBJECT
private:
    QLineEdit* txtCard;
    QLineEdit* txtPin;

public:
    explicit LoginScreen(QWidget* parent = nullptr);

signals:
    void goBack();
    void loginSuccess(User* user);

private slots:
    void onLogin();
};

#endif