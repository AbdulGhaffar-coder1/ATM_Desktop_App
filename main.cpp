#include <QApplication>
#include "UI/MainMenu.h"
#include "UI/CreateAccountScreen.h"
#include "UI/LoginScreen.h"
#include "UI/Dashboard.h"
#include "Services/ApiService.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    ApiService api;
    MainMenu menu;
    CreateAccountScreen createScreen(&api);
    LoginScreen loginScreen(&api);
    Dashboard* dashboard = nullptr;

    QObject::connect(&menu, &MainMenu::goToCreateAccount, [&]() {
        menu.hide();
        createScreen.show();
    });

    QObject::connect(&createScreen, &CreateAccountScreen::goBack, [&]() {
        createScreen.hide();
        menu.show();
    });

    QObject::connect(&menu, &MainMenu::goToLogin, [&]() {
        menu.hide();
        loginScreen.show();
    });

    QObject::connect(&loginScreen, &LoginScreen::goBack, [&]() {
        loginScreen.hide();
        menu.show();
    });

    QObject::connect(&loginScreen, &LoginScreen::loginSuccess,
                     [&](const QString& cardNumber, const QString& name) {
        loginScreen.hide();
        dashboard = new Dashboard(cardNumber, name, &api);
        QObject::connect(dashboard, &Dashboard::logout, [&]() {
            api.logout();
            dashboard->close();
            dashboard->deleteLater();
            dashboard = nullptr;
            menu.show();
        });
        dashboard->show();
    });

    menu.show();
    return app.exec();
}