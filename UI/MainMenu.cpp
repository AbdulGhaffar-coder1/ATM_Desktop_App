#include "MainMenu.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QWidget>
#include <QFont>
using namespace std;

MainMenu::MainMenu(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("ATM System - Main Menu");
    resize(450, 350);

    QWidget* central = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(central);

    QLabel* title = new QLabel("Welcome to SMIU ATM", central);
    title->setFont(QFont("Arial", 18, QFont::Bold));
    title->setAlignment(Qt::AlignCenter);

    QPushButton* btnCreate = new QPushButton("Create New Account", central);
    QPushButton* btnLogin = new QPushButton("Use ATM (Login)", central);

    btnCreate->setMinimumHeight(50);
    btnLogin->setMinimumHeight(50);

    layout->addStretch();
    layout->addWidget(title);
    layout->addSpacing(20);
    layout->addWidget(btnCreate);
    layout->addWidget(btnLogin);
    layout->addStretch();

    setCentralWidget(central);

    connect(btnCreate, &QPushButton::clicked, this, &MainMenu::onCreateClicked);
    connect(btnLogin, &QPushButton::clicked, this, &MainMenu::onLoginClicked);
}

void MainMenu::onCreateClicked() { emit goToCreateAccount(); }
void MainMenu::onLoginClicked()  { emit goToLogin(); }