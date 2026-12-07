#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <string>
#include <vector>
#include "../Models/User.h"
using namespace std;

// Singleton: one database object for the whole app
class DataManager {
private:
    vector<User*> users;
    string dataFile;

    DataManager();
    void saveToFile();
    void loadFromFile();

public:
    static DataManager& getInstance();

    ~DataManager();

    // Account
    User* createAccount(string name, string email, string pin, double initialDeposit);
    User* authenticate(string cardNumber, string pin);
    User* findUser(string cardNumber);

    // ATM Operations
    bool deposit(string card, double amount);
    bool withdraw(string card, double amount);
    bool transfer(string fromCard, string toCard, double amount, string pin);
    bool changePin(string card, string oldPin, string newPin);
    vector<Transaction> getStatement(string card);
};

#endif