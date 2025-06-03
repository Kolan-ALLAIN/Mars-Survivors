QT += core gui widgets
CONFIG += c++17
QT += core gui sql


SOURCES += \
    database/database.cpp \
    main.cpp \
    screens/creditsmenu.cpp \
    screens/gamedisplay.cpp \
    screens/maindisplay.cpp \
    screens/homemenu.cpp \
    screens/optionsmenu.cpp \
    screens/defaitescreen.cpp \
    screens/leaderboard.cpp \
    screens/victorysceen.cpp

HEADERS += \
    database/database.h \
    screens/creditsmenu.h \
    screens/gamedisplay.h \
    screens/maindisplay.h \
    screens/homemenu.h \
    screens/optionsmenu.h \
    screens/defaitescreen.h \
    screens/leaderboard.h \
    screens/victorysceen.h

FORMS += \
    screens/homemenu.ui \
    screens/creditsmenu.ui \
    screens/gamedisplay.ui \
    screens/leaderboard.ui \
    screens/optionsmenu.ui \
    screens/defaitescreen.ui \
    screens/victorysceen.ui

RESOURCES +=
