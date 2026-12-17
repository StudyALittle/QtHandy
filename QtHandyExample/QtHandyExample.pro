QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

msvc {
    QMAKE_CFLAGS += /utf-8
    QMAKE_CXXFLAGS += /utf-8
}

include($$PWD/../Global.pri)
include($$PWD/../QtHandy/QtHandyLib.pri)

INCLUDEPATH += component

SOURCES += \
    component/generalwidget.cpp \
    example/buttonwidget.cpp \
    example/checkboxwidget.cpp \
    example/comboboxwidget.cpp \
    example/datetimewidget.cpp \
    example/labelwidget.cpp \
    example/lineeditwidget.cpp \
    example/pagingwidget.cpp \
    example/popupwidget.cpp \
    example/progressbarwidget.cpp \
    example/tablewidget.cpp \
    example/texteditwidget.cpp \
    examplewidget.cpp \
    main.cpp

HEADERS += \
    component/generalwidget.h \
    example/buttonwidget.h \
    example/checkboxwidget.h \
    example/comboboxwidget.h \
    example/datetimewidget.h \
    example/labelwidget.h \
    example/lineeditwidget.h \
    example/pagingwidget.h \
    example/popupwidget.h \
    example/progressbarwidget.h \
    example/tablewidget.h \
    example/texteditwidget.h \
    examplewidget.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    res.qrc
