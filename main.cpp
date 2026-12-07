#include <QApplication>
#include "UI/MainMenu.h"
#include "UI/CreateAccountScreen.h"
#include "UI/LoginScreen.h"
#include "UI/Dashboard.h"
using namespace std;

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    // Screens
    MainMenu menu;
    CreateAccountScreen createScreen;
    LoginScreen loginScreen;

    // Navigation: Main -> Create Account
    QObject::connect(&menu, &MainMenu::goToCreateAccount, [&]() {
        menu.hide();
        createScreen.show();
    });

    // Navigation: Create Account -> Back
    QObject::connect(&createScreen, &CreateAccountScreen::goBack, [&]() {
        createScreen.hide();
        menu.show();
    });

    // Navigation: Main -> Login
    QObject::connect(&menu, &MainMenu::goToLogin, [&]() {
        menu.hide();
        loginScreen.show();
    });

    // Navigation: Login -> Back
    QObject::connect(&loginScreen, &LoginScreen::goBack, [&]() {
        loginScreen.hide();
        menu.show();
    });

    // Navigation: Login -> Dashboard (passes User object)
    QObject::connect(&loginScreen, &LoginScreen::loginSuccess, [&](User* user) {
        loginScreen.hide();
        Dashboard dash(user);
        QObject::connect(&dash, &Dashboard::logout, [&]() {
            dash.close();
            menu.show();
        });
        dash.show();
    });

    menu.show();
    return app.exec();
}