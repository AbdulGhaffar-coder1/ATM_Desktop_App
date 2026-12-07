#include "LoginScreen.h"
#include "../Services/DataManager.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QWidget>
#include <QMessageBox>
using namespace std;

LoginScreen::LoginScreen(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("ATM Login");
    resize(400, 250);

    QWidget* central = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(central);

    QFormLayout* form = new QFormLayout();
    txtCard = new QLineEdit(central);
    txtPin = new QLineEdit(central);
    txtPin->setEchoMode(QLineEdit::Password);

    form->addRow("Card Number:", txtCard);
    form->addRow("PIN:", txtPin);

    QPushButton* btnLogin = new QPushButton("Login", central);
    QPushButton* btnBack = new QPushButton("Back to Menu", central);

    mainLayout->addSpacing(15);
    mainLayout->addLayout(form);
    mainLayout->addWidget(btnLogin);
    mainLayout->addWidget(btnBack);

    setCentralWidget(central);

    connect(btnLogin, &QPushButton::clicked, this, &LoginScreen::onLogin);
    connect(btnBack, &QPushButton::clicked, this, &LoginScreen::goBack);
}

void LoginScreen::onLogin() {
    string card = txtCard->text().toStdString();
    string pin = txtPin->text().toStdString();

    User* u = DataManager::getInstance().authenticate(card, pin);
    if (u) {
        txtCard->clear(); txtPin->clear();
        emit loginSuccess(u);
    } else {
        QMessageBox::critical(this, "Login Failed", "Invalid card number or PIN!");
    }
}