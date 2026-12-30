# The game in the terminal

lessThan(QT_MAJOR_VERSION, 6): error("Das Wahre Schlagerfest needs Qt 6")

QT += core gui widgets

TARGET = das_wahre_schlagerfest_console
TEMPLATE = app
CONFIG += c++17

!wasm:!msvc {
  # High warning levels
  QMAKE_CXXFLAGS += -Wall -Wextra -Wshadow -Wnon-virtual-dtor -pedantic -Werror
}

include(das_wahre_schlagerfest.pri)

SOURCES += main.cpp

CONFIG += console
CONFIG -= app_bundle
