#include "Dashboard.h"
#include "../Services/ApiService.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QWidget>
#include <QMessageBox>
#include <QInputDialog>
#include <QLineEdit>
#include <QJsonArray>
#include <QJsonValue>
#include <QRegularExpression>

Dashboard::Dashboard(const QString& cardNumber, const QString& name, ApiService* apiService,
                     QWidget* parent)
    : QMainWindow(parent), api(apiService), currentCard(cardNumber) {
    setWindowTitle("ATM Dashboard");
    resize(500, 420);

    QWidget* central = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(central);

    QLabel* lblName = new QLabel("Customer: " + name, central);
    lblBalance = new QLabel("Current Balance: loading...", central);
    lblBalance->setStyleSheet("font-size: 20px; font-weight: bold; color: green;");

    mainLayout->addWidget(lblName);
    mainLayout->addWidget(lblBalance);
    mainLayout->addSpacing(10);

    QHBoxLayout* row1 = new QHBoxLayout();
    QPushButton* btnBalance = new QPushButton("Check Balance", central);
    QPushButton* btnWithdraw = new QPushButton("Withdraw", central);
    QPushButton* btnDeposit = new QPushButton("Deposit", central);
    row1->addWidget(btnBalance);
    row1->addWidget(btnWithdraw);
    row1->addWidget(btnDeposit);

    QHBoxLayout* row2 = new QHBoxLayout();
    QPushButton* btnTransfer = new QPushButton("Transfer", central);
    QPushButton* btnPin = new QPushButton("Change PIN", central);
    QPushButton* btnStmt = new QPushButton("Mini Statement", central);
    row2->addWidget(btnTransfer);
    row2->addWidget(btnPin);
    row2->addWidget(btnStmt);

    QPushButton* btnLogout = new QPushButton("Logout", central);
    btnLogout->setStyleSheet("background-color: #e74c3c; color: white;");

    mainLayout->addLayout(row1);
    mainLayout->addLayout(row2);
    mainLayout->addStretch();
    mainLayout->addWidget(btnLogout);

    setCentralWidget(central);

    connect(btnBalance, &QPushButton::clicked, this, &Dashboard::refreshBalance);
    connect(btnWithdraw, &QPushButton::clicked, this, &Dashboard::onWithdraw);
    connect(btnDeposit, &QPushButton::clicked, this, &Dashboard::onDeposit);
    connect(btnTransfer, &QPushButton::clicked, this, &Dashboard::onTransfer);
    connect(btnPin, &QPushButton::clicked, this, &Dashboard::onChangePin);
    connect(btnStmt, &QPushButton::clicked, this, &Dashboard::onStatement);
    connect(btnLogout, &QPushButton::clicked, this, &Dashboard::logout);
    connect(api, &ApiService::requestFinished, this, &Dashboard::onRequestFinished);

    refreshBalance();
}

void Dashboard::trackRequest(quint64 requestId, const QString& action) {
    pendingRequests.insert(requestId, action);
}

void Dashboard::refreshBalance() {
    trackRequest(api->getBalance(currentCard), "balance");
}

void Dashboard::onWithdraw() {
    bool ok = false;
    const double amount = QInputDialog::getDouble(
        this, "Withdraw", "Amount (PKR):", 1000, 0.01, 1000000, 2, &ok);
    if (!ok) return;

    trackRequest(api->withdraw(currentCard, amount), "withdraw");
}

void Dashboard::onDeposit() {
    bool ok = false;
    const double amount = QInputDialog::getDouble(
        this, "Deposit", "Amount (PKR):", 1000, 0.01, 1000000, 2, &ok);
    if (!ok) return;

    trackRequest(api->deposit(currentCard, amount), "deposit");
}

void Dashboard::onTransfer() {
    bool cardOk = false;
    const QString toCard = QInputDialog::getText(
        this, "Transfer", "To Card Number:", QLineEdit::Normal, "", &cardOk).trimmed();
    if (!cardOk || toCard.isEmpty()) return;

    bool amountOk = false;
    const double amount = QInputDialog::getDouble(
        this, "Transfer", "Amount (PKR):", 1000, 0.01, 1000000, 2, &amountOk);
    if (!amountOk) return;

    bool pinOk = false;
    const QString pin = QInputDialog::getText(
        this, "Transfer", "Confirm PIN:", QLineEdit::Password, "", &pinOk);
    if (!pinOk) return;

    trackRequest(api->transfer(currentCard, toCard, amount, pin), "transfer");
}

void Dashboard::onChangePin() {
    bool oldPinOk = false;
    const QString oldPin = QInputDialog::getText(
        this, "Change PIN", "Old PIN:", QLineEdit::Password, "", &oldPinOk);
    if (!oldPinOk) return;

    bool newPinOk = false;
    const QString newPin = QInputDialog::getText(
        this, "Change PIN", "New 4-digit PIN:", QLineEdit::Password, "", &newPinOk);
    if (!newPinOk) return;

    if (!QRegularExpression("^[0-9]{4}$").match(newPin).hasMatch()) {
        QMessageBox::warning(this, "Invalid PIN", "The new PIN must contain exactly 4 digits.");
        return;
    }

    trackRequest(api->changePin(currentCard, oldPin, newPin), "changePin");
}

void Dashboard::onStatement() {
    trackRequest(api->getStatement(currentCard), "statement");
}

void Dashboard::onRequestFinished(
    quint64 requestId, bool success, const QString& message, const QJsonObject& data) {
    const auto request = pendingRequests.find(requestId);
    if (request == pendingRequests.end()) return;

    const QString action = request.value();
    pendingRequests.erase(request);

    if (!success) {
        QMessageBox::critical(this, "Request Failed", message);
        return;
    }

    if (action == "balance") {
        const QJsonValue balanceValue = data.value("balance");
        if (!balanceValue.isDouble()) {
            QMessageBox::critical(this, "Invalid API Response",
                "The balance response must include a numeric 'balance' field.");
            return;
        }
        lblBalance->setText("Current Balance: PKR " + QString::number(balanceValue.toDouble(), 'f', 2));
        return;
    }

    if (action == "statement") {
        const QJsonValue transactionsValue = data.value("transactions");
        if (!transactionsValue.isArray()) {
            QMessageBox::critical(this, "Invalid API Response",
                "The statement response must include a 'transactions' array.");
            return;
        }

        const QJsonArray transactions = transactionsValue.toArray();
        QString statement = "=== Mini Statement ===\n\n";
        int shown = 0;
        for (qsizetype index = transactions.size() - 1; index >= 0 && shown < 5; --index, ++shown) {
            const QJsonObject transaction = transactions.at(index).toObject();
            statement += transaction.value("type").toString() + " | PKR "
                + QString::number(transaction.value("amount").toDouble(), 'f', 2) + " | "
                + transaction.value("date").toString();
            const QString note = transaction.value("note").toString();
            if (!note.isEmpty()) statement += " | " + note;
            statement += '\n';
        }
        if (transactions.isEmpty()) statement += "No transactions yet.";
        QMessageBox::information(this, "Statement", statement);
        return;
    }

    if (message.isEmpty()) {
        QMessageBox::information(this, "Success", "Request completed successfully.");
    } else {
        QMessageBox::information(this, "Success", message);
    }

    if (action == "withdraw" || action == "deposit" || action == "transfer") {
        refreshBalance();
    }
}
