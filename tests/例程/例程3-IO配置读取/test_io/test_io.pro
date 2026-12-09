#-------------------------------------------------
#
# Project created by QtCreator 2019-04-01T19:49:43
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = test_io
TEMPLATE = app


SOURCES += main.cpp\
        mainwindow.cpp \
    zmcaux.cpp
HEADERS  += mainwindow.h\
        zmotion.h \
    zmcaux.h
FORMS    += mainwindow.ui



unix:!macx: LIBS += -L$$PWD/../../ -lzmotion

INCLUDEPATH += $$PWD/../../
DEPENDPATH += $$PWD/../../

unix:!macx: LIBS += -L$$PWD/./ -lzmotion

INCLUDEPATH += $$PWD/.
DEPENDPATH += $$PWD/.
