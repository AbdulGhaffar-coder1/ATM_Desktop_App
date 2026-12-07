#ifndef APISERVICE_H
#define APISERVICE_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonObject>
#include <string>
using namespace std;

// This class will replace DataManager once your C# API runs on localhost.
// Example base URL: http://localhost:5000/api
class ApiService : public QObject {
    Q_OBJECT
private:
    QNetworkAccessManager* network;
    QString baseUrl;

public:
    explicit ApiService(QObject* parent = nullptr);

    void login(string card, string pin);
    void createAccount(string name, string email, string pin, double deposit);
    void getBalance(string card);
    void withdraw(string card, double amount);
    void deposit(string card, double amount);
    void transfer(string from, string to, double amount, string pin);

signals:
    void loginResult(bool success, QString message, QJsonObject data);
    void operationResult(bool success, QString message, QJsonObject data);
};

#endif