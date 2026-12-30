# Tests for the game, with code coverage measured in CI
# Run with: ./das_wahre_schlagerfest_test

lessThan(QT_MAJOR_VERSION, 6): error("Das Wahre Schlagerfest needs Qt 6")

QT += core gui widgets

TARGET = das_wahre_schlagerfest_test
TEMPLATE = app
CONFIG += c++17

!wasm:!msvc {
  # High warning levels
  QMAKE_CXXFLAGS += -Wall -Wextra -Wshadow -Wnon-virtual-dtor -pedantic -Werror
}

include(das_wahre_schlagerfest.pri)

SOURCES += das_wahre_schlagerfest_test.cpp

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

QT += testlib
CONFIG += console
CONFIG -= app_bundle
