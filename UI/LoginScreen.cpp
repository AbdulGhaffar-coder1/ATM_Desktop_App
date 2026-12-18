#include "LoginScreen.h"
#include "../Services/ApiService.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QWidget>
#include <QMessageBox>

LoginScreen::LoginScreen(ApiService* apiService, QWidget* parent)
    : QMainWindow(parent), api(apiService) {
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

    btnLogin = new QPushButton("Login", central);
    btnBack = new QPushButton("Back to Menu", central);

    mainLayout->addSpacing(15);
    mainLayout->addLayout(form);
    mainLayout->addWidget(btnLogin);
    mainLayout->addWidget(btnBack);

    setCentralWidget(central);

    connect(btnLogin, &QPushButton::clicked, this, &LoginScreen::onLogin);
    connect(btnBack, &QPushButton::clicked, this, &LoginScreen::goBack);
    connect(api, &ApiService::requestFinished, this, &LoginScreen::onRequestFinished);
}

void LoginScreen::onLogin() {
    if (pendingRequestId != 0) return;

    const QString card = txtCard->text().trimmed();
    const QString pin = txtPin->text();
    if (card.isEmpty() || pin.isEmpty()) {
        QMessageBox::warning(this, "Invalid Input", "Enter your card number and PIN.");
        return;
    }

    btnLogin->setEnabled(false);
    btnBack->setEnabled(false);
    pendingRequestId = api->login(card, pin);
}

void LoginScreen::onRequestFinished(
    quint64 requestId, bool success, const QString& message, const QJsonObject& data) {
    if (requestId != pendingRequestId) return;

    pendingRequestId = 0;
    btnLogin->setEnabled(true);
    btnBack->setEnabled(true);
    if (!success) {
        QMessageBox::critical(this, "Login Failed", message);
        return;
    }

    const QString cardNumber = data.value("cardNumber").toString();
    const QString name = data.value("name").toString();
    if (cardNumber.isEmpty() || name.isEmpty()) {
        QMessageBox::critical(this, "Invalid API Response",
            "The login response must include 'cardNumber' and 'name'.");
        return;
    }

    txtCard->clear();
    txtPin->clear();
    emit loginSuccess(cardNumber, name);
}