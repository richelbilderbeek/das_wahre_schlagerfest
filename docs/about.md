# About

Das Wahre Schlagerfest is programmed in C++17 using the STL
and [Qt 6](https://www.qt.io).

## Truly Fun

Das Wahre Schlagerfest is a Truly Fun game.
The definition of Truly Fun is:

> There is nothing that introduces stress/urgency
> and whatever you do, you cannot die

## Build

On Debian or Ubuntu:

```bash
sudo apt install build-essential qt6-base-dev libsfml-dev pkgconf
qmake6 das_wahre_schlagerfest.pro
make
./das_wahre_schlagerfest
```

To build and run the tests:

```bash
qmake6 das_wahre_schlagerfest_test.pro
make
./das_wahre_schlagerfest_test
```

To build the Debian package:

```bash
sudo apt install build-essential debhelper qt6-base-dev
dpkg-buildpackage --build=binary --no-sign
```

To work on the game in Qt Creator, open `das_wahre_schlagerfest.pro`.

See the workflow `.github/workflows/build_game.yaml`
for how the browser version is built.

## I want to contribute

Awesome!

You can collaborate by

- adding a [GitHub issue](https://github.com/richelbilderbeek/das_wahre_schlagerfest/issues):
  this can be a question, suggestion, or whatever
- forking this repository, making the changes, and submitting a pull request

## History

Das Wahre Schlagerfest is a game that was programmed on the 30th of September 2003
during a 'Spass programmieren' session.
It is the one game that can be played on a theme party with theme 'Germany',
or as a substitute for the Oktoberfest.
If you want a beer or bratwurst, you can just go fetching one
without fear of losing the game!

In 2012, [Das Wahre Schlagerfest (VCL)](https://richelbilderbeek.github.io/DasWahreSchlagerfestVcl/)
was renamed to Das Wahre Schlagerfest and ported to Qt Creator.

The source code for the Nintendo DS version is hosted at
[the Das Wahre Schlagerfest NDS GitHub](https://github.com/richelbilderbeek/DasWahreSchlagerfestNds).
