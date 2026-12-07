#include "User.h"
#include <random>
#include <ctime>
#include <sstream>
using namespace std;

User::User(string card, string n, string e, string p, double bal)
    : cardNumber(card), name(n), email(e), pin(p), balance(bal) {}

string User::getCardNumber() const { return cardNumber; }
string User::getName() const       { return name; }
string User::getEmail() const      { return email; }
double User::getBalance() const    { return balance; }
vector<Transaction> User::getTransactions() const { return transactions; }

bool User::checkPin(const string& inputPin) const {
    return pin == inputPin;
}

void User::setPin(const string& newPin) { pin = newPin; }
void User::setBalance(double bal) { if (bal >= 0) balance = bal; }

void User::addTransaction(const Transaction& t) {
    transactions.push_back(t);
}

void User::deposit(double amount) {
    balance += amount;
}

bool User::withdraw(double amount) {
    if (amount <= 0) return false;
    if (amount > balance) return false;
    balance -= amount;
    return true;
}

string User::generateCardNumber() {
    // 16 random digits, e.g. 4821 7390 1124 8830 style (no spaces in storage)
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dis(0, 9);

    string card = "4"; // start like a Visa card
    for (int i = 0; i < 15; i++) {
        card += to_string(dis(gen));
    }
    return card;
}