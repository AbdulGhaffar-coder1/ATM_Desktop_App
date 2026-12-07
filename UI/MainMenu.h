#ifndef MAINMENU_H
#define MAINMENU_H

#include <QMainWindow>
class QPushButton;

class MainMenu : public QMainWindow {
    Q_OBJECT
public:
    explicit MainMenu(QWidget* parent = nullptr);

signals:
    void goToCreateAccount();
    void goToLogin();

private slots:
    void onCreateClicked();
    void onLoginClicked();
};

#endif