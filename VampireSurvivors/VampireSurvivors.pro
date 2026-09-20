#-------------------------------------------------
#
# Project created by QtCreator 2026-08-10T11:12:58
#
#-------------------------------------------------

QT       += core gui
QT += multimedia
QT += network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = VampireSurvivors
TEMPLATE = app
INCLUDEPATH += $$PWD/Headers

SOURCES +=\
    core/entity.cpp \
    core/gameworld.cpp \
    core/gameengine.cpp \
    core/tilemap.cpp \
    systems/animationsystem.cpp \
    systems/inputsystem.cpp \
    systems/movementsystem.cpp \
    systems/weaponsystem.cpp \
    systems/damagesystem.cpp \
    systems/enemyspawnsystem.cpp \
    systems/exporbsystem.cpp \
    systems/levelupsystem.cpp \
    systems/camerasystem.cpp \
    systems/rendersystem.cpp \
    ui/gamewidget.cpp \
    ui/upgradepanel.cpp \
    ui/minimap.cpp \
    ui/hud.cpp \
    main.cpp \
    weapons/feijian.cpp \
    weapons/fireball.cpp \
    weapons/liuxingchui.cpp \
    wl/leaderboardclient.cpp \
    wl/logindialog.cpp

HEADERS  += \
    core/entity.h \
    core/gameworld.h \
    core/gameengine.h \
    components/components.h \
    core/tilemap.h \
    systems/animationsystem.h \
    systems/inputsystem.h \
    systems/movementsystem.h \
    systems/weaponsystem.h \
    systems/damagesystem.h \
    systems/enemyspawnsystem.h \
    systems/exporbsystem.h \
    systems/levelupsystem.h \
    systems/camerasystem.h \
    systems/rendersystem.h \
    ui/gamewidget.h \
    ui/upgradepanel.h \
    ui/minimap.h \
    ui/hud.h \
    weapons/feijian.h \
    weapons/fireball.h \
    weapons/liuxingchui.h \
    wl/leaderboardclient.h \
    wl/logindialog.h

FORMS    +=

RESOURCES += \
    myres.qrc
