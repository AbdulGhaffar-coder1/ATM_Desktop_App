#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QMainWindow>
#include "../Models/User.h"
class QLabel;

class Dashboard : public QMainWindow {
    Q_OBJECT
private:
    User* currentUser;
    QLabel* lblBalance;
    QLabel* lblName;

public:
    explicit Dashboard(User* user, QWidget* parent = nullptr);

signals:
    void logout();

private slots:
    void onWithdraw();
    void onDeposit();
    void onTransfer();
    void onChangePin();
    void onStatement();
    void refreshBalance();
};

#endif