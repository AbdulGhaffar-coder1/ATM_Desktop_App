#ifndef CREATEACCOUNTSCREEN_H
#define CREATEACCOUNTSCREEN_H

#include <QMainWindow>
#include <QJsonObject>
#include <QtGlobal>
class QLineEdit;
class QPushButton;
class ApiService;

class CreateAccountScreen : public QMainWindow {
    Q_OBJECT
private:
    ApiService* api;
    QLineEdit* txtName;
    QLineEdit* txtEmail;
    QLineEdit* txtPin;
    QLineEdit* txtDeposit;
    QPushButton* btnRegister;
    QPushButton* btnBack;
    quint64 pendingRequestId = 0;

public:
    explicit CreateAccountScreen(ApiService* api, QWidget* parent = nullptr);

signals:
    void goBack();

private slots:
    void onRegister();
    void onRequestFinished(quint64 requestId, bool success, const QString& message, const QJsonObject& data);
};

#endif