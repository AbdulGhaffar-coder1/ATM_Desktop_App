#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QHash>
#include <QJsonObject>
#include <QMainWindow>
#include <QString>

class ApiService;
class QLabel;

class Dashboard : public QMainWindow {
    Q_OBJECT
private:
    ApiService* api;
    QString currentCard;
    QLabel* lblBalance;
    QHash<quint64, QString> pendingRequests;

    void trackRequest(quint64 requestId, const QString& action);

public:
    explicit Dashboard(const QString& cardNumber, const QString& name, ApiService* api,
                       QWidget* parent = nullptr);

signals:
    void logout();

private slots:
    void onWithdraw();
    void onDeposit();
    void onTransfer();
    void onChangePin();
    void onStatement();
    void refreshBalance();
    void onRequestFinished(quint64 requestId, bool success, const QString& message, const QJsonObject& data);
};

#endif
