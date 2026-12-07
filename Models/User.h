#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
#include "Transaction.h"
using namespace std;

class User {
private:
    string cardNumber;
    string name;
    string email;
    string pin;
    double balance;
    vector<Transaction> transactions;

public:
    User(string card, string n, string e, string p, double bal);

    // Getters (Encapsulation)
    string getCardNumber() const;
    string getName() const;
    string getEmail() const;
    double getBalance() const;
    vector<Transaction> getTransactions() const;

    // Logic
    bool checkPin(const string& inputPin) const;
    void setPin(const string& newPin);
    void setBalance(double bal);
    void addTransaction(const Transaction& t);
    void deposit(double amount);
    bool withdraw(double amount);

    // Generate a unique 16-digit card number
    static string generateCardNumber();
};

#endif