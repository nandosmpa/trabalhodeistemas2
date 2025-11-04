QT       += widgets
CONFIG   += c++17
TEMPLATE = app
TARGET   = trens

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    train.cpp

HEADERS += \
    mainwindow.h \
    train.h \
    shared_regions.h \
    region_utils.h

FORMS += \
    mainwindow.ui
