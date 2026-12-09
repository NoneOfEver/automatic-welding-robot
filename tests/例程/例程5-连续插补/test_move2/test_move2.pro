#-------------------------------------------------
#
# Project created by QtCreator 2019-04-09T22:53:48
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = test_move2
TEMPLATE = app


SOURCES += main.cpp\
        mainwindow.cpp \
    zmcaux.cpp

HEADERS  += mainwindow.h\
            zmotion.h \
    zmcaux.h


FORMS    += mainwindow.ui


unix:!macx: LIBS += -L$$PWD/./ -lzmotion

INCLUDEPATH += $$PWD/.
DEPENDPATH += $$PWD/.
