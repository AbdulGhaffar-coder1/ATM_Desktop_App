#include "ApiService.h"
#include <QNetworkRequest>
#include <QJsonDocument>
using namespace std;

ApiService::ApiService(QObject* parent) : QObject(parent) {
    network = new QNetworkAccessManager(this);
    baseUrl = "http://localhost:5000/api"; // Your C# API port from launchSettings.json
}

void ApiService::login(string card, string pin) {
    QJsonObject body;
    body["cardNumber"] = QString::fromStdString(card);
    body["pin"] = QString::fromStdString(pin);

    QNetworkRequest req(QUrl(baseUrl + "/atm/login"));
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QNetworkReply* reply = network->post(req, QJsonDocument(body).toJson());

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
        QJsonObject obj = doc.object();
        bool ok = obj["success"].toBool();
        emit loginResult(ok, obj["message"].toString(), obj);
        reply->deleteLater();
    });
}

void ApiService::createAccount(string name, string email, string pin, double deposit) {
    QJsonObject body;
    body["name"] = QString::fromStdString(name);
    body["email"] = QString::fromStdString(email);
    body["pin"] = QString::fromStdString(pin);
    body["initialDeposit"] = deposit;

    QNetworkRequest req(QUrl(baseUrl + "/atm/register"));
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    QNetworkReply* reply = network->post(req, QJsonDocument(body).toJson());

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
        emit operationResult(doc.object()["success"].toBool(),
                             doc.object()["message"].toString(), doc.object());
        reply->deleteLater();
    });
}

void ApiService::getBalance(string card) {
    QNetworkRequest req(QUrl(baseUrl + "/atm/balance?card=" + QString::fromStdString(card)));
    QNetworkReply* reply = network->get(req);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
        emit operationResult(true, "", doc.object());
        reply->deleteLater();
    });
}

void ApiService::withdraw(string card, double amount) {
    QJsonObject body;
    body["cardNumber"] = QString::fromStdString(card);
    body["amount"] = amount;
    QNetworkRequest req(QUrl(baseUrl + "/atm/withdraw"));
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    QNetworkReply* reply = network->post(req, QJsonDocument(body).toJson());
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
        emit operationResult(doc.object()["success"].toBool(),
                             doc.object()["message"].toString(), doc.object());
        reply->deleteLater();
    });
}

void ApiService::deposit(string card, double amount) {
    QJsonObject body;
    body["cardNumber"] = QString::fromStdString(card);
    body["amount"] = amount;
    QNetworkRequest req(QUrl(baseUrl + "/atm/deposit"));
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    QNetworkReply* reply = network->post(req, QJsonDocument(body).toJson());
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
        emit operationResult(doc.object()["success"].toBool(),
                             doc.object()["message"].toString(), doc.object());
        reply->deleteLater();
    });
}

void ApiService::transfer(string from, string to, double amount, string pin) {
    QJsonObject body;
    body["fromCard"] = QString::fromStdString(from);
    body["toCard"] = QString::fromStdString(to);
    body["amount"] = amount;
    body["pin"] = QString::fromStdString(pin);
    QNetworkRequest req(QUrl(baseUrl + "/atm/transfer"));
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    QNetworkReply* reply = network->post(req, QJsonDocument(body).toJson());
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
        emit operationResult(doc.object()["success"].toBool(),
                             doc.object()["message"].toString(), doc.object());
        reply->deleteLater();
    });
}