#-------------------------------------------------
#
# Project created by QtCreator 2024-06-30T11:14:54
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = GamePlane
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


SOURCES += \
        main.cpp \
        gamescene.cpp \
    map.cpp \
    plane.cpp \
    bullet.cpp \
    enemyplane.cpp \
    bomb.cpp \
    gamelogin.cpp \
    choose.cpp \
    gameend.cpp \
    boss.cpp

HEADERS += \
        gamescene.h \
    config.h \
    map.h \
    plane.h \
    bullet.h \
    enemyplane.h \
    bomb.h \
    gamelogin.h \
    choose.h \
    gameend.h \
    boss.h

FORMS += \
        gamescene.ui \
    gamelogin.ui \
    choose.ui \
    gameend.ui

RESOURCES += \
    pngres.qrc

CONFIG +=resources_big

QT += core gui multimedia

RC_ICONS = game.ico
