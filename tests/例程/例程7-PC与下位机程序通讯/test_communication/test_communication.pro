#-------------------------------------------------
#
# Project created by QtCreator 2019-04-14T22:52:41
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = test_communication
SOURCES += main.cpp\
        mainwindow.cpp \
    zmcaux.cpp

HEADERS  += mainwindow.h \
    zmotion.h \
    zmcaux.h


HEADERS  += mainwindow.h

FORMS    += mainwindow.ui



unix:!macx: LIBS += -L$$PWD/../../ -lzmotion

INCLUDEPATH += $$PWD/../../
DEPENDPATH += $$PWD/../../

unix:!macx: LIBS += -L$$PWD/./ -lzmotion

INCLUDEPATH += $$PWD/.
DEPENDPATH += $$PWD/.
