# The rules of the game, used by all versions

SOURCES += \
    daswahreschlagerfestjoystick.cpp \
    daswahreschlagerfestmenudialog.cpp \
    daswahreschlagerfestterminal.cpp \
    daswahreschlagerfesttile.cpp \
    daswahreschlagerfestwidget.cpp

HEADERS += \
    daswahreschlagerfestcursor.h \
    daswahreschlagerfestdisplay.h \
    daswahreschlagerfestjoystick.h \
    daswahreschlagerfestkey.h \
    daswahreschlagerfestmenudialog.h \
    daswahreschlagerfestterminal.h \
    daswahreschlagerfesttile.h \
    daswahreschlagerfestwidget.h

# Joystick support is optional and desktop-only.
# Use CONFIG+=no_joystick to build without it
!wasm:!msvc:!no_joystick {
  CONFIG += link_pkgconfig
  packagesExist(sfml-window) {
    PKGCONFIG += sfml-window
    DEFINES += USE_SFML_FOR_JOYSTICK_SUPPORT
  }
}
