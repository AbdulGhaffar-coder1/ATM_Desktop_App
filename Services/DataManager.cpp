#include "DataManager.h"
#include <fstream>
#include <sstream>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDateTime>
#include <algorithm>
using namespace std;

DataManager::DataManager() {
    dataFile = "atm_data.json";
    loadFromFile();
}

DataManager& DataManager::getInstance() {
    static DataManager instance;
    return instance;
}

DataManager::~DataManager() {
    saveToFile();
    for (User* u : users) delete u;
}

void DataManager::saveToFile() {
    QJsonArray arr;
    for (User* u : users) {
        QJsonObject obj;
        obj["card"] = QString::fromStdString(u->getCardNumber());
        obj["name"] = QString::fromStdString(u->getName());
        obj["email"] = QString::fromStdString(u->getEmail());
        obj["balance"] = u->getBalance();

        // NOTE: For learning we store PIN as-is.
        // In production: HASH it (like you'll do in C# with BCrypt).
        // We keep PIN only in memory; here we save a placeholder.
        obj["pin"] = QString(); // not persisted in plain file for demo safety

        QJsonArray txArr;
        for (const Transaction& t : u->getTransactions()) {
            QJsonObject tx;
            tx["type"] = QString::fromStdString(t.getType());
            tx["amount"] = t.getAmount();
            tx["date"] = QString::fromStdString(t.getDate());
            tx["note"] = QString::fromStdString(t.getNote());
            txArr.append(tx);
        }
        obj["transactions"] = txArr;
        arr.append(obj);
    }

    QJsonDocument doc(arr);
    ofstream out(dataFile);
    if (out.is_open()) {
        out << doc.toJson().toStdString();
        out.close();
    }
}

void DataManager::loadFromFile() {
    ifstream in(dataFile);
    if (!in.is_open()) return;

    stringstream buffer;
    buffer << in.rdbuf();
    in.close();

    QJsonDocument doc = QJsonDocument::fromJson(QByteArray::fromStdString(buffer.str()));
    if (!doc.isArray()) return;

    for (const QJsonValue& val : doc.array()) {
        QJsonObject obj = val.toObject();
        string card = obj["card"].toString().toStdString();
        string name = obj["name"].toString().toStdString();
        string email = obj["email"].toString().toStdString();
        double bal = obj["balance"].toDouble();

        User* u = new User(card, name, email, "0000", bal);

        for (const QJsonValue& tv : obj["transactions"].toArray()) {
            QJsonObject tx = tv.toObject();
            u->addTransaction(Transaction(
                tx["type"].toString().toStdString(),
                tx["amount"].toDouble(),
                tx["date"].toString().toStdString(),
                tx["note"].toString().toStdString()
            ));
        }
        users.push_back(u);
    }
}

User* DataManager::findUser(string cardNumber) {
    for (User* u : users) {
        if (u->getCardNumber() == cardNumber) return u;
    }
    return nullptr;
}

User* DataManager::createAccount(string name, string email, string pin, double initialDeposit) {
    string card = User::generateCardNumber();
    // Ensure uniqueness
    while (findUser(card)) card = User::generateCardNumber();

    User* u = new User(card, name, email, pin, initialDeposit);
    string now = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss").toStdString();
    u->addTransaction(Transaction("ACCOUNT_OPEN", initialDeposit, now, "Initial deposit"));
    users.push_back(u);
    saveToFile();
    return u;
}

User* DataManager::authenticate(string cardNumber, string pin) {
    User* u = findUser(cardNumber);
    if (u && u->checkPin(pin)) return u;
    return nullptr;
}

bool DataManager::deposit(string card, double amount) {
    User* u = findUser(card);
    if (!u || amount <= 0) return false;
    u->deposit(amount);
    string now = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss").toStdString();
    u->addTransaction(Transaction("DEPOSIT", amount, now));
    saveToFile();
    return true;
}

bool DataManager::withdraw(string card, double amount) {
    User* u = findUser(card);
    if (!u) return false;
    if (!u->withdraw(amount)) return false;
    string now = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss").toStdString();
    u->addTransaction(Transaction("WITHDRAW", amount, now));
    saveToFile();
    return true;
}

bool DataManager::transfer(string fromCard, string toCard, double amount, string pin) {
    User* from = findUser(fromCard);
    User* to = findUser(toCard);
    if (!from || !to || amount <= 0) return false;
    if (!from->checkPin(pin)) return false;
    if (!from->withdraw(amount)) return false;
    to->deposit(amount);

    string now = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss").toStdString();
    from->addTransaction(Transaction("TRANSFER_OUT", amount, now, "To " + toCard));
    to->addTransaction(Transaction("TRANSFER_IN", amount, now, "From " + fromCard));
    saveToFile();
    return true;
}

bool DataManager::changePin(string card, string oldPin, string newPin) {
    User* u = findUser(card);
    if (!u || !u->checkPin(oldPin)) return false;
    if (newPin.length() != 4) return false;
    u->setPin(newPin);
    saveToFile();
    return true;
}

vector<Transaction> DataManager::getStatement(string card) {
    User* u = findUser(card);
    if (!u) return {};
    return u->getTransactions();
}