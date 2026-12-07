#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
using namespace std;

class Transaction {
private:
    string type;        // "DEPOSIT", "WITHDRAW", "TRANSFER"
    double amount;
    string date;
    string note;

public:
    Transaction(string t, double amt, string d, string n = "");

    string getType() const;
    double getAmount() const;
    string getDate() const;
    string getNote() const;

    // Serialize for JSON saving
    string toString() const;
};

#endif