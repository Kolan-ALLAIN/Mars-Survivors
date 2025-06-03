QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    building/building.cpp \
    building/cannon.cpp \
    building/obstacle.cpp \
    building/weapon.cpp \
    game.cpp \
    enemies/enemies.cpp \
    enemies/soldier.cpp \
    main.cpp \
    screens/creditsmenu.cpp \
    screens/gamedisplay.cpp \
    screens/gameoverscreen.cpp \
    screens/maindisplay.cpp \
    screens/homemenu.cpp \
    screens/optionsmenu.cpp \
    screens/leaderboard.cpp \
    screens/victoryscreen.cpp

HEADERS += \
    building/building.h \
    building/cannon.h \
    building/obstacle.h \
    building/weapon.h \
    game.h \
    enemies/enemies.h \
    enemies/soldier.h \
    screens/creditsmenu.h \
    screens/gamedisplay.h \
    screens/gameoverscreen.h \
    screens/maindisplay.h \
    screens/homemenu.h \
    screens/optionsmenu.h \
    screens/leaderboard.h \
    screens/victoryscreen.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

FORMS += \
    screens/homemenu.ui \
    screens/creditsmenu.ui \
    screens/gamedisplay.ui \
    screens/leaderboard.ui \
    screens/optionsmenu.ui \
    screens/victoryscreen.ui \
    screens/gameoverscreen.ui

RESOURCES += \
    ressources.qrc

DISTFILES +=
