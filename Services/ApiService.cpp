#include "ApiService.h"

#include <QCoreApplication>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QSettings>
#include <QUrl>
#include <QUrlQuery>

namespace {
QString responseMessage(const QJsonObject& data, const QString& fallback) {
    const QString message = data.value("message").toString();
    if (!message.isEmpty()) return message;

    const QString detail = data.value("detail").toString();
    if (!detail.isEmpty()) return detail;

    const QString title = data.value("title").toString();
    return title.isEmpty() ? fallback : title;
}
}

ApiService::ApiService(QObject* parent)
    : QObject(parent), network(new QNetworkAccessManager(this)), nextRequestId(1), loginRequestId(0) {
    QSettings settings(QCoreApplication::applicationDirPath() + "/atm.ini", QSettings::IniFormat);
    baseUrl = qEnvironmentVariable(
        "ATM_API_BASE_URL", settings.value("api/baseUrl", "http://localhost:5000/api").toString()).trimmed();
    while (baseUrl.endsWith('/')) baseUrl.chop(1);
}

void ApiService::logout() {
    accessToken.clear();
}

quint64 ApiService::sendRequest(const QNetworkRequest& request, const QByteArray& body, bool isGet) {
    const quint64 requestId = nextRequestId++;
    QNetworkReply* reply = isGet ? network->get(request) : network->post(request, body);

    connect(reply, &QNetworkReply::finished, this, [this, reply, requestId]() {
        const QByteArray responseBody = reply->readAll();
        QJsonParseError parseError;
        const QJsonDocument document = QJsonDocument::fromJson(responseBody, &parseError);
        const QJsonObject data = document.isObject() ? document.object() : QJsonObject();

        QString message;
        bool success = false;
        if (reply->error() != QNetworkReply::NoError) {
            message = responseMessage(data, reply->errorString());
        } else if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
            message = "The API returned an invalid JSON object.";
        } else if (!data.value("success").isBool()) {
            message = responseMessage(data, "The API response must include a boolean 'success' field.");
        } else {
            success = data.value("success").toBool();
            message = responseMessage(data, success ? "Request completed." : "The API request failed.");
        }

        if (requestId == loginRequestId) {
            loginRequestId = 0;
            const QString token = data.value("accessToken").toString();
            if (success && token.isEmpty()) {
                success = false;
                message = "The login response must include an 'accessToken'.";
            } else if (success) {
                accessToken = token;
            }
        }

        emit requestFinished(requestId, success, message, data);
        reply->deleteLater();
    });

    return requestId;
}

quint64 ApiService::get(const QString& path) {
    QNetworkRequest request(QUrl(baseUrl + path));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    if (!accessToken.isEmpty()) {
        request.setRawHeader("Authorization", "Bearer " + accessToken.toUtf8());
    }
    return sendRequest(request, QByteArray(), true);
}

quint64 ApiService::post(const QString& path, const QJsonObject& body, bool authenticated) {
    QNetworkRequest request(QUrl(baseUrl + path));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    if (authenticated && !accessToken.isEmpty()) {
        request.setRawHeader("Authorization", "Bearer " + accessToken.toUtf8());
    }
    return sendRequest(request, QJsonDocument(body).toJson(QJsonDocument::Compact), false);
}

quint64 ApiService::login(const QString& card, const QString& pin) {
    accessToken.clear();
    loginRequestId = post("/atm/login", {
        {"cardNumber", card},
        {"pin", pin}
    }, false);
    return loginRequestId;
}

quint64 ApiService::createAccount(
    const QString& name, const QString& email, const QString& pin, double initialDeposit) {
    return post("/atm/register", {
        {"name", name},
        {"email", email},
        {"pin", pin},
        {"initialDeposit", initialDeposit}
    }, false);
}

quint64 ApiService::getBalance(const QString& card) {
    QUrl url(baseUrl + "/atm/balance");
    QUrlQuery query;
    query.addQueryItem("card", card);
    url.setQuery(query);

    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    if (!accessToken.isEmpty()) {
        request.setRawHeader("Authorization", "Bearer " + accessToken.toUtf8());
    }
    return sendRequest(request, QByteArray(), true);
}

quint64 ApiService::withdraw(const QString& card, double amount) {
    return post("/atm/withdraw", {
        {"cardNumber", card},
        {"amount", amount}
    });
}

quint64 ApiService::deposit(const QString& card, double amount) {
    return post("/atm/deposit", {
        {"cardNumber", card},
        {"amount", amount}
    });
}

quint64 ApiService::transfer(
    const QString& fromCard, const QString& toCard, double amount, const QString& pin) {
    return post("/atm/transfer", {
        {"fromCard", fromCard},
        {"toCard", toCard},
        {"amount", amount},
        {"pin", pin}
    });
}

quint64 ApiService::changePin(const QString& card, const QString& oldPin, const QString& newPin) {
    return post("/atm/change-pin", {
        {"cardNumber", card},
        {"oldPin", oldPin},
        {"newPin", newPin}
    });
}

quint64 ApiService::getStatement(const QString& card) {
    QUrl url(baseUrl + "/atm/statement");
    QUrlQuery query;
    query.addQueryItem("card", card);
    url.setQuery(query);

    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    if (!accessToken.isEmpty()) {
        request.setRawHeader("Authorization", "Bearer " + accessToken.toUtf8());
    }
    return sendRequest(request, QByteArray(), true);
}
