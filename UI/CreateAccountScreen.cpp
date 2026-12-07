#include "CreateAccountScreen.h"
#include "../Services/DataManager.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QWidget>
#include <QMessageBox>
#include <QRegularExpressionValidator>
using namespace std;

CreateAccountScreen::CreateAccountScreen(QWidget* parent) : QMainWindow(parent) {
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

    QPushButton* btnRegister = new QPushButton("Register", central);
    QPushButton* btnBack = new QPushButton("Back to Menu", central);

    mainLayout->addSpacing(15);
    mainLayout->addLayout(form);
    mainLayout->addWidget(btnRegister);
    mainLayout->addWidget(btnBack);

    setCentralWidget(central);

    connect(btnRegister, &QPushButton::clicked, this, &CreateAccountScreen::onRegister);
    connect(btnBack, &QPushButton::clicked, this, &CreateAccountScreen::goBack);
}

void CreateAccountScreen::onRegister() {
    string name = txtName->text().toStdString();
    string email = txtEmail->text().toStdString();
    string pin = txtPin->text().toStdString();
    double deposit = txtDeposit->text().toDouble();

    if (name.empty() || email.empty() || pin.length() != 4 || deposit <= 0) {
        QMessageBox::warning(this, "Invalid Input",
            "Please fill all fields correctly. PIN must be 4 digits and deposit > 0.");
        return;
    }

    User* u = DataManager::getInstance().createAccount(name, email, pin, deposit);

    QMessageBox::information(this, "Account Created",
        "Your ATM Card Number is:\n\n" + QString::fromStdString(u->getCardNumber()) +
        "\n\nPlease save it carefully!");

    txtName->clear(); txtEmail->clear(); txtPin->clear(); txtDeposit->clear();
    emit goBack();
}