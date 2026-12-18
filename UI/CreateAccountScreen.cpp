#include "CreateAccountScreen.h"
#include "../Services/ApiService.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QWidget>
#include <QMessageBox>
#include <QRegularExpressionValidator>

CreateAccountScreen::CreateAccountScreen(ApiService* apiService, QWidget* parent)
    : QMainWindow(parent), api(apiService) {
    setWindowTitle("Create Account");
    resize(400, 320);

    QWidget* central = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(central);

    QFormLayout* form = new QFormLayout();
    txtName = new QLineEdit(central);
    txtEmail = new QLineEdit(central);
    txtPin = new QLineEdit(central);
    txtPin->setEchoMode(QLineEdit::Password);
    txtPin->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-9]{4}"), this));
    txtDeposit = new QLineEdit(central);

    form->addRow("Full Name:", txtName);
    form->addRow("Email:", txtEmail);
    form->addRow("Set 4-digit PIN:", txtPin);
    form->addRow("Initial Deposit (PKR):", txtDeposit);

    btnRegister = new QPushButton("Register", central);
    btnBack = new QPushButton("Back to Menu", central);

    mainLayout->addSpacing(15);
    mainLayout->addLayout(form);
    mainLayout->addWidget(btnRegister);
    mainLayout->addWidget(btnBack);

    setCentralWidget(central);

    connect(btnRegister, &QPushButton::clicked, this, &CreateAccountScreen::onRegister);
    connect(btnBack, &QPushButton::clicked, this, &CreateAccountScreen::goBack);
    connect(api, &ApiService::requestFinished, this, &CreateAccountScreen::onRequestFinished);
}

void CreateAccountScreen::onRegister() {
    if (pendingRequestId != 0) return;

    bool depositIsNumber = false;
    const double initialDeposit = txtDeposit->text().toDouble(&depositIsNumber);
    const QString pin = txtPin->text();
    if (txtName->text().trimmed().isEmpty() || txtEmail->text().trimmed().isEmpty()
        || pin.size() != 4 || !depositIsNumber || initialDeposit <= 0) {
        QMessageBox::warning(this, "Invalid Input",
            "Please fill all fields correctly. PIN must be 4 digits and deposit > 0.");
        return;
    }

    btnRegister->setEnabled(false);
    btnBack->setEnabled(false);
    pendingRequestId = api->createAccount(
        txtName->text().trimmed(), txtEmail->text().trimmed(), pin, initialDeposit);
}

void CreateAccountScreen::onRequestFinished(
    quint64 requestId, bool success, const QString& message, const QJsonObject& data) {
    if (requestId != pendingRequestId) return;

    pendingRequestId = 0;
    btnRegister->setEnabled(true);
    btnBack->setEnabled(true);
    if (!success) {
        QMessageBox::critical(this, "Account Creation Failed", message);
        return;
    }

    const QString cardNumber = data.value("cardNumber").toString();
    if (cardNumber.isEmpty()) {
        QMessageBox::critical(this, "Invalid API Response",
            "The account was created, but the API response did not include 'cardNumber'.");
        return;
    }

    QMessageBox::information(this, "Account Created",
        "Your ATM Card Number is:\n\n" + cardNumber + "\n\nPlease save it carefully!");
    txtName->clear();
    txtEmail->clear();
    txtPin->clear();
    txtDeposit->clear();
    emit goBack();
}