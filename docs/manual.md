# Manual

Get three of the same tiles in a row to remove these:
horizontally, vertically or diagonally.

Key         |What it does
------------|---------------------------------------------------
Left, right |Move the tile to the side
Down        |Move the tile down, until it stays where it is
Escape      |Go back to the menu

The game waits for you: a tile only moves when you move it.
So, if you want a beer or bratwurst, you can fetch one
without fear of losing the game!

The game is lost when the whole arena is filled, so that there is no room for a new tile.
This should be impossible: a computer never lost in 20 million random moves.

The game can never be won. This is part of the joke.
Did you get the 'Game Won' screen anyway? Then please
[contact Richèl Bilderbeek](https://github.com/richelbilderbeek/das_wahre_schlagerfest/issues)
and describe how you achieved this impossible feat!

## Joystick

The game can be controlled with a joystick too,
when you [build it yourself on Linux](about.md#build), with SFML.
The downloads and the browser version do not support a joystick.

How it works:
move it to the left, right or down to move the tile.
In the menu, move it up or down to select a button and press its first button.
During a game, its first button goes back to the menu.

## Console version

Das Wahre Schlagerfest can be played in the terminal too.
To build it, on Debian or Ubuntu:

```bash
sudo apt install build-essential qt6-base-dev libsfml-dev pkgconf
qmake6 das_wahre_schlagerfest_console.pro
make
```

Then either play it with the keys `a`, `s`, `d` and `q`,
or see the computer play:

```bash
./das_wahre_schlagerfest_console --play
./das_wahre_schlagerfest_console --demo
```
