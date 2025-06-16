QT += core gui widgets sql
CONFIG += c++17


SOURCES += \
    buildings/rock.cpp \
    effects/effect.cpp \
    effects/burn.cpp \
    effects/shockwave.cpp \
    effects/slowdown.cpp \
    effects/stun.cpp \
    buildings/flamethrower.cpp \
    buildings/gigalaser.cpp \
    buildings/interfacebuilding.cpp \
    buildings/minigun.cpp \
    buildings/rocket.cpp \
    buildings/rocketlauncher.cpp \
    buildings/shockwavegrenadelauncher.cpp \
    buildings/spadefloor.cpp \
    buildings/tesla.cpp \
    buildings/wall.cpp \
    enemies/drone.cpp \
    enemies/general.cpp \
    enemies/jetpack.cpp \
    enemies/kamikaze.cpp \
    enemies/kraken.cpp \
    enemies/robot.cpp \
    enemies/sapper.cpp \
    enemies/scout.cpp \
    enemies/tank.cpp \
    enemies/ufo.cpp \
    projectiles/buildingprojectile.cpp \
    projectiles/bullet.cpp \
    projectiles/enemybullet.cpp \
    projectiles/enemymissile.cpp \
    projectiles/enemyprojectile.cpp \
    projectiles/missile.cpp \
    projectiles/projectile.cpp \
    buildings/extractor.cpp \
    buildings/production.cpp \
    buildings/solarpanel.cpp \
    enemies/enemy.cpp \
    buildings/building.cpp \
    buildings/cannon.cpp \
    buildings/obstacle.cpp \
    buildings/weapon.cpp \
    game.cpp \
    enemies/soldier.cpp \
    database/database.cpp \
    main.cpp \
    projectiles/robotdisablingmissile.cpp \
    projectiles/shockwavegrenade.cpp \
    screens/creditsmenu.cpp \
    screens/gamedisplay.cpp \
    screens/gameoverscreen.cpp \
    screens/maindisplay.cpp \
    screens/homemenu.cpp \
    screens/optionsmenu.cpp \
    screens/leaderboard.cpp \
    screens/victoryscreen.cpp \
    wave.cpp

HEADERS += \
    buildings/rock.h \
    effects/effect.h \
    effects/burn.h \
    effects/shockwave.h \
    effects/slowdown.h \
    effects/stun.h \
    buildings/flamethrower.h \
    buildings/gigalaser.h \
    buildings/interfacebuilding.h \
    buildings/minigun.h \
    buildings/rocket.h \
    buildings/rocketlauncher.h \
    buildings/shockwavegrenadelauncher.h \
    buildings/spadefloor.h \
    buildings/tesla.h \
    buildings/wall.h \
    enemies/drone.h \
    enemies/general.h \
    enemies/jetpack.h \
    enemies/kamikaze.h \
    enemies/kraken.h \
    enemies/robot.h \
    enemies/sapper.h \
    enemies/scout.h \
    enemies/tank.h \
    enemies/ufo.h \
    global.h \
    projectiles/buildingprojectile.h \
    projectiles/bullet.h \
    projectiles/enemybullet.h \
    projectiles/enemymissile.h \
    projectiles/enemyprojectile.h \
    projectiles/missile.h \
    projectiles/projectile.h \
    buildings/extractor.h \
    buildings/production.h \
    buildings/solarpanel.h \
    enemies/enemy.h \
    buildings/building.h \
    buildings/cannon.h \
    buildings/obstacle.h \
    buildings/weapon.h \
    game.h \
    enemies/soldier.h \
    database/database.h \
    projectiles/robotdisablingmissile.h \
    projectiles/shockwavegrenade.h \
    screens/creditsmenu.h \
    screens/gamedisplay.h \
    screens/gameoverscreen.h \
    screens/maindisplay.h \
    screens/homemenu.h \
    screens/optionsmenu.h \
    screens/leaderboard.h \
    screens/victoryscreen.h \
    wave.h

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
