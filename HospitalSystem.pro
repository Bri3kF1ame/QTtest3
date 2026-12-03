QT       += core gui sql
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

DEFINES += DEV_STUDENT_ID=\\\\"2024414290428\\\\" \
           DEV_STUDENT_NAME=\\\\"莫琳\\"

TARGET = HospitalSystem
TEMPLATE = app

SOURCES += \
    main.cpp \
    dbmanager.cpp \
    loginwidget.cpp \
    mainwindow.cpp \
    patientwidget.cpp \
    patienteditdialog.cpp \
    sexdelegate.cpp \
    doctorwidget.cpp \
    deptwidget.cpp \
    historywidget.cpp

HEADERS += \
    dbmanager.h \
    loginwidget.h \
    mainwindow.h \
    patientwidget.h \
    patienteditdialog.h \
    sexdelegate.h \
    doctorwidget.h \
    deptwidget.h \
    historywidget.h
