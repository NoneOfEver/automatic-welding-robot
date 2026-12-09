#-------------------------------------------------
#
# Project created by QtCreator 2017-02-22T21:38:14
#
#-------------------------------------------------
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
QT       += core gui

TARGET = single_move
TEMPLATE = app

DEPENDPATH += .
INCLUDEPATH += .
SOURCES += main.cpp\
        mainwindow.cpp \
    zmcaux.cpp

HEADERS  += mainwindow.h \
    zmotion.h \
    zmcaux.h

FORMS    += mainwindow.ui



unix:!macx: LIBS += -L$$PWD/./ -lzmotion

INCLUDEPATH += $$PWD/.
DEPENDPATH += $$PWD/.
