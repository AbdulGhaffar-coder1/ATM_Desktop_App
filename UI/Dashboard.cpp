#include "Dashboard.h"
#include "../Services/DataManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QWidget>
#include <QMessageBox>
#include <QInputDialog>
#include <QDateTime>
#include <sstream>
using namespace std;

Dashboard::Dashboard(User* user, QWidget* parent) : QMainWindow(parent), currentUser(user) {
    setWindowTitle("ATM Dashboard");
    resize(500, 420);

    QWidget* central = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(central);

    lblName = new QLabel("Customer: " + QString::fromStdString(currentUser->getName()), central);
    lblBalance = new QLabel("", central);
    lblBalance->setStyleSheet("font-size: 20px; font-weight: bold; color: green;");

    mainLayout->addWidget(lblName);
    mainLayout->addWidget(lblBalance);
    mainLayout->addSpacing(10);

    // Row 1
    QHBoxLayout* row1 = new QHBoxLayout();
    QPushButton* btnBalance = new QPushButton("Check Balance", central);
    QPushButton* btnWithdraw = new QPushButton("Withdraw", central);
    QPushButton* btnDeposit = new QPushButton("Deposit", central);
    row1->addWidget(btnBalance);
    row1->addWidget(btnWithdraw);
    row1->addWidget(btnDeposit);

    // Row 2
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

    refreshBalance();
}

void Dashboard::refreshBalance() {
    ostringstream oss;
    oss << "Current Balance: PKR " << currentUser->getBalance();
    lblBalance->setText(QString::fromStdString(oss.str()));
}

void Dashboard::onWithdraw() {
    bool ok;
    double amount = QInputDialog::getDouble(this, "Withdraw", "Amount (PKR):", 1000, 0, 1000000, 2, &ok);
    if (!ok) return;

    if (DataManager::getInstance().withdraw(currentUser->getCardNumber(), amount)) {
        QMessageBox::information(this, "Success", "Withdrawal successful!");
        refreshBalance();
    } else {
        QMessageBox::critical(this, "Failed", "Invalid amount or insufficient balance!");
    }
}

void Dashboard::onDeposit() {
    bool ok;
    double amount = QInputDialog::getDouble(this, "Deposit", "Amount (PKR):", 1000, 0.01, 1000000, 2, &ok);
    if (!ok) return;

    if (DataManager::getInstance().deposit(currentUser->getCardNumber(), amount)) {
        QMessageBox::information(this, "Success", "Deposit successful!");
        refreshBalance();
    }
}

void Dashboard::onTransfer() {
    bool ok1, ok2, ok3;
    string toCard = QInputDialog::getText(this, "Transfer", "To Card Number:", QLineEdit::Normal, "", &ok1).toStdString();
    if (!ok1 || toCard.empty()) return;
    double amount = QInputDialog::getDouble(this, "Transfer", "Amount (PKR):", 1000, 0.01, 1000000, 2, &ok2);
    if (!ok2) return;
    string pin = QInputDialog::getText(this, "Transfer", "Confirm PIN:", QLineEdit::Password, "", &ok3).toStdString();
    if (!ok3) return;

    if (DataManager::getInstance().transfer(currentUser->getCardNumber(), toCard, amount, pin)) {
        QMessageBox::information(this, "Success", "Transfer completed!");
        refreshBalance();
    } else {
        QMessageBox::critical(this, "Failed", "Transfer failed! Check PIN, balance, or card number.");
    }
}

void Dashboard::onChangePin() {
    bool ok1, ok2;
    string oldPin = QInputDialog::getText(this, "Change PIN", "Old PIN:", QLineEdit::Password, "", &ok1).toStdString();
    if (!ok1) return;
    string newPin = QInputDialog::getText(this, "Change PIN", "New 4-digit PIN:", QLineEdit::Password, "", &ok2).toStdString();
    if (!ok2) return;

    if (DataManager::getInstance().changePin(currentUser->getCardNumber(), oldPin, newPin)) {
        QMessageBox::information(this, "Success", "PIN changed successfully!");
    } else {
        QMessageBox::critical(this, "Failed", "Old PIN incorrect or new PIN invalid!");
    }
}

void Dashboard::onStatement() {
    vector<Transaction> txs = DataManager::getInstance().getStatement(currentUser->getCardNumber());
    string msg = "=== Mini Statement ===\n\n";
    int count = 0;
    for (auto it = txs.rbegin(); it != txs.rend() && count < 5; ++it, count++) {
        msg += it->toString() + "\n";
    }
    if (txs.empty()) msg += "No transactions yet.";
    QMessageBox::information(this, "Statement", QString::fromStdString(msg));
}