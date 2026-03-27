QT       += core widgets concurrent

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

SOURCES += \
    main.cpp \
    MainWindow.cpp \
    FileProcessor.cpp

HEADERS += \
    MainWindow.h \
    FileProcessor.h

FORMS += \
    MainWindow.ui