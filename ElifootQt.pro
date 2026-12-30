QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = ElifootQt
TEMPLATE = app

SOURCES += main.cpp \
           MainWindow.cpp \
           LeagueManager.cpp

HEADERS  += MainWindow.h \
            LeagueManager.h \
            Models.h
