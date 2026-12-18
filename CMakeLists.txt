cmake_minimum_required(VERSION 3.16)
project(ATM_Desktop_App LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)   # REQUIRED for Qt signals/slots (Q_OBJECT)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

configure_file(atm.ini.example atm.ini COPYONLY)

add_executable(ATM_Desktop_App
    main.cpp
    Models/Transaction.h Models/Transaction.cpp
    Models/User.h Models/User.cpp
    Services/DataManager.h Services/DataManager.cpp
    Services/ApiService.h Services/ApiService.cpp
    UI/MainMenu.h UI/MainMenu.cpp
    UI/CreateAccountScreen.h UI/CreateAccountScreen.cpp
    UI/LoginScreen.h UI/LoginScreen.cpp
    UI/Dashboard.h UI/Dashboard.cpp
)

target_link_libraries(ATM_Desktop_App PRIVATE Qt6::Widgets Qt6::Network)