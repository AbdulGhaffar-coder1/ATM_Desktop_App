#ifndef APISERVICE_H
#define APISERVICE_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QJsonObject>
#include <QString>
#include <QtGlobal>

class QNetworkRequest;

class ApiService : public QObject {
    Q_OBJECT
private:
    QNetworkAccessManager* network;
    QString baseUrl;
    QString accessToken;
    quint64 nextRequestId;
    quint64 loginRequestId;

    quint64 get(const QString& path);
    quint64 post(const QString& path, const QJsonObject& body, bool authenticated = true);
    quint64 sendRequest(const QNetworkRequest& request, const QByteArray& body, bool isGet);

public:
    explicit ApiService(QObject* parent = nullptr);
    void logout();

    quint64 login(const QString& card, const QString& pin);
    quint64 createAccount(const QString& name, const QString& email, const QString& pin, double initialDeposit);
    quint64 getBalance(const QString& card);
    quint64 withdraw(const QString& card, double amount);
    quint64 deposit(const QString& card, double amount);
    quint64 transfer(const QString& fromCard, const QString& toCard, double amount, const QString& pin);
    quint64 changePin(const QString& card, const QString& oldPin, const QString& newPin);
    quint64 getStatement(const QString& card);

signals:
    void requestFinished(quint64 requestId, bool success, QString message, QJsonObject data);
};

#endif
