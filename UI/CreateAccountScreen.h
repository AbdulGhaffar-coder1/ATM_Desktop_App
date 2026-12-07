#ifndef CREATEACCOUNTSCREEN_H
#define CREATEACCOUNTSCREEN_H

#include <QMainWindow>
class QLineEdit;

class CreateAccountScreen : public QMainWindow {
    Q_OBJECT
private:
    QLineEdit* txtName;
    QLineEdit* txtEmail;
    QLineEdit* txtPin;
    QLineEdit* txtDeposit;

public:
    explicit CreateAccountScreen(QWidget* parent = nullptr);

signals:
    void goBack();

private slots:
    void onRegister();
};

#endif