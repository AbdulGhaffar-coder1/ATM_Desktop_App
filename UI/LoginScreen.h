#ifndef LOGINSCEEN_H
#define LOGINSCEEN_H

#include <QMainWindow>
#include <QJsonObject>
#include <QtGlobal>
class QLineEdit;
class QPushButton;
class ApiService;

class LoginScreen : public QMainWindow {
    Q_OBJECT
private:
    ApiService* api;
    QLineEdit* txtCard;
    QLineEdit* txtPin;
    QPushButton* btnLogin;
    QPushButton* btnBack;
    quint64 pendingRequestId = 0;

public:
    explicit LoginScreen(ApiService* api, QWidget* parent = nullptr);

signals:
    void goBack();
    void loginSuccess(QString cardNumber, QString name);

private slots:
    void onLogin();
    void onRequestFinished(quint64 requestId, bool success, const QString& message, const QJsonObject& data);
};

#endif