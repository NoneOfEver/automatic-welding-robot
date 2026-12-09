#-------------------------------------------------
#
# Project created by QtCreator 2019-04-21T19:42:54
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = single_home
TEMPLATE = app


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
