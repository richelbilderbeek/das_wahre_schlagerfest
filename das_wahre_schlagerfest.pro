# The game: use a Desktop kit for the desktop version,
# use a WebAssembly kit for the browser version

lessThan(QT_MAJOR_VERSION, 6): error("Das Wahre Schlagerfest needs Qt 6")

QT += core gui widgets

TARGET = das_wahre_schlagerfest
TEMPLATE = app
CONFIG += c++17

!wasm:!msvc {
  # High warning levels
  QMAKE_CXXFLAGS += -Wall -Wextra -Wshadow -Wnon-virtual-dtor -pedantic -Werror
}

include(das_wahre_schlagerfest.pri)

SOURCES += qtmain.cpp

SOURCES += \
    qtdaswahreschlagerfestmenudialog.cpp \
    qtdaswahreschlagerfestwidget.cpp

HEADERS += \
    qtdaswahreschlagerfestmenudialog.h \
    qtdaswahreschlagerfestwidget.h

FORMS += \
    qtdaswahreschlagerfestmenudialog.ui

RESOURCES += \
    DasWahreSchlagerfest.qrc
