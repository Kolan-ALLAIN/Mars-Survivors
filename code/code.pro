QT += core gui widgets
CONFIG += c++17
QT += core gui sql


SOURCES += \
    Projectile/buildingprojectile.cpp \
    Projectile/bullet.cpp \
    Projectile/enemyprojectile.cpp \
    Projectile/projectile.cpp \
    building/extractor.cpp \
    building/production.cpp \
    building/solarpanel.cpp \
    enemies/enemy.cpp \
    building/building.cpp \
    building/cannon.cpp \
    building/obstacle.cpp \
    building/weapon.cpp \
    game.cpp \
    enemies/soldier.cpp \
    database/database.cpp \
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
    Projectile/buildingprojectile.h \
    Projectile/bullet.h \
    Projectile/enemyprojectile.h \
    Projectile/projectile.h \
    building/extractor.h \
    building/production.h \
    building/solarpanel.h \
    enemies/enemy.h \
    building/building.h \
    building/cannon.h \
    building/obstacle.h \
    building/weapon.h \
    game.h \
    enemies/soldier.h \
    database/database.h \
    screens/creditsmenu.h \
    screens/gamedisplay.h \
    screens/gameoverscreen.h \
    screens/maindisplay.h \
    screens/homemenu.h \
    screens/optionsmenu.h \
    screens/leaderboard.h \
    screens/victoryscreen.h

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
