<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

# Requirements

These are the requirements of Das Wahre Schlagerfest.
The status of a requirement is 'Done' or 'To do'.
Its proof links to the proof that it is done, or to its GitHub issue.

## 1. Requirements

The requirements of these requirements.

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R1.1 | All requirements are kept in `docs/requirements.md`, in a table for each section | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L295) |
| R1.1.1 | A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof' | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L303) |
| R1.1.2 | The status of a requirement is 'Done' or 'To do' | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L312) |
| R1.1.3 | The 'Proof' column links to one or more pieces of proof that the requirement is done: a test in the code, a screenshot or a GitHub issue that has been closed with success | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L321) |
| R1.1.4 | The pieces of proof are numbered, e.g. '1, 2, 3' | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L335) |
| R1.1.5 | The proof for a requirement with the 'To do' status always links to a GitHub issue | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L348) |
| R1.2 | Each requirement has a number, `Ra.b`, where `a` is its section and `b` its place in the section (and `Ra.b.c` for a part of a requirement) | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L357) |
| R1.2.1 | Each requirement that is done, and can be tested by code, is tested by one minimal test, of which the documentation says which requirement it tests, such as `/// Tests R1.2: ...` | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L367) |
| R1.3 | The section headings are numbered successively, starting at 1, such as '1. Requirements'. The requirements of a section start with the number of their section, such as `R1.`, and are numbered successively, as are their parts | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L382) |
| R1.4 | When a requirement mentions another section, such as [the screen](#4-screen) or [the website](#8-website), it links to that section | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L407) |

## 2. Game

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R2.1 | Das Wahre Schlagerfest is a Truly Fun Game with an Oktoberfest theme | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L433) |
| R2.2 | The goal is to get three of the same tiles in a row, horizontally, vertically or diagonally, to remove these | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L439) |
| R2.3 | The game is played with the arrow keys | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L472) |
| R2.4 | The goal of the game is to be simple and fun and not too serious | Done | [1](screenshots/DasWahreSchlagerfest_5_2.png) |
| R2.5 | The game can be played at a theme party with theme 'Germany': a player can fetch a beer or bratwurst without fear of losing the game, as a tile only moves when the player moves it | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L485) |
| R2.6 | The game can never be won. This is part of the joke | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L496) |
| R2.7 | The game describes itself as 'Truly Fun', written in title case. 'Truly Fun' is defined as 'There is nothing that introduces stress/urgency and whatever you do, you cannot die' | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L512) |

## 3. Rules

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R3.1 | The game starts with an empty board of 9 x 5 squares and a beer at the top | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L529) |
| R3.2 | The left and right arrow keys move the tile, but not out of the board or through other tiles | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L539) |
| R3.3 | The down arrow key moves the tile down. When it cannot go further down, it stays there and a new tile appears at the top | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L558) |
| R3.4 | Three of the same tiles in a row are removed, after which the tiles above these fall down. This can give another three in a row | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L577) |
| R3.5 | To prevent the game being won, the game only produces tiles of one type when there are many of that type: a new tile is a beer if there are more than five beers on the board, else a bratwurst if there are more than five bratwursts, else one of the two at random | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L595) |
| R3.6 | The game is lost when the whole arena is filled with blocks, i.e. there is no room for a new block to move down. This should be impossible to achieve | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L622) |
| R3.7 | Each game has different tiles | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L639) |

## 4. Screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R4.1 | The game starts with a menu with the buttons 'Start', 'About' and 'Quit' | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L661), [2](screenshots/DasWahreSchlagerfest_5_1_menu.png) |
| R4.2 | The squares show a beer, a bratwurst or the background image. The latter is an empty square | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L674), [2](screenshots/DasWahreSchlagerfest_5_2.png) |
| R4.3 | The board scales to the size of the window | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L696) |
| R4.4 | The Escape key goes back to the menu | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L713) |
| R4.5 | When the arena is filled, even though this should be impossible to achieve, the game shows a 'Game Won' screen. It invites the player to contact Richèl Bilderbeek and describe how he/she achieved this impossible feat. After that, any key except the arrow keys goes back to the menu | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L726), [2](screenshots/DasWahreSchlagerfest_next_version_game_won.png) |
| R4.6 | 'About' shows the version of the game and its license | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L755) |
| R4.7 | The image of the beer is AI generated, to prevent copyright issues | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L766), [2](screenshots/DasWahreSchlagerfest_5_2.png) |
| R4.8 | The game can be controlled with a joystick too, when [built on Linux with SFML](about.md#build) | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L774) |
| R4.9 | The console version shows the game in the terminal, in which a human or the computer can play | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L824) |
| R4.10 | The bratwurst is an AI generated image, in the same style as the beer. It is only a bratwurst and does not contain a bread bun, nor sauce | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L846), [2](screenshots/DasWahreSchlagerfest_5_2.png) |
| R4.11 | The background image is an AI generated image, in the same style as the beer and bratwurst. In subtle greytones only, it shows a stereotypical beautiful, young adult woman smiling | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L861), [2](screenshots/DasWahreSchlagerfest_5_2.png) |
| R4.12 | The moving blocks, i.e. the beer and the bratwurst, have a black border rectangle, to indicate that these are blocks in a block game | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L886), [2](screenshots/DasWahreSchlagerfest_next_version.png) |

## 5. Technical

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R5.1 | The code is at <https://github.com/richelbilderbeek/das_wahre_schlagerfest> | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L923) |
| R5.2 | Written in C++17 | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L929) |
| R5.3 | The game uses Qt 6 | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L935) |
| R5.4 | The game is free software, with the GPL 3.0 license | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L942) |
| R5.5 | Das Wahre Schlagerfest has a 100% code coverage | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L949) |
| R5.6 | Each requirement that can be tested by code, must be tested by code. Such requirements provide proof by a direct link to the test with which the requirement is tested | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L968) |

## 6. Platforms and release

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R6.1 | The game is cross-platform: it runs on Linux and Windows | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L982) |
| R6.2 | The Windows version can be downloaded and runs without installing Qt | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L989) |
| R6.3 | The game can be played in a web browser | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L996) |
| R6.4 | The game can be played on [itch.io](https://richelbilderbeek.itch.io/das-wahre-schlagerfest) | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1003) |
| R6.5 | Every change to the game is uploaded to itch.io automatically | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1009) |
| R6.6 | The game can be downloaded as a Debian package, for Debian 13 and Ubuntu 24.04 or newer | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1016) |
| R6.7 | A new GitHub release is created upon each release, with the Windows version and the Debian package | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1024) |

## 7. Continuous integration

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R7.1 | A CI script checks that the game builds and that its tests pass | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1037) |
| R7.2 | A CI script checks that the code coverage is 100% | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1044) |
| R7.3 | A CI script checks that the desktop versions start and keep running | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1050) |
| R7.4 | A CI script checks that the browser version works, by playing it in a browser | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1056) |
| R7.5 | A CI script checks the style of all Markdown files | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1062) |
| R7.6 | A CI script checks the spelling of all Markdown files | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1068) |
| R7.7 | A CI script checks for broken links | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1074) |
| R7.8 | A CI script checks that the Debian package installs, runs and uninstalls on clean Debian and Ubuntu systems | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1080) |
| R7.9 | The game's code coverage is displayed as a badge in the root `README.md` file | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1091) |

## 8. Website

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R8.1 | There is a Zensical website about the game, that is updated by a CI script | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1099) |
| R8.2 | The 'Play' page has the game, playable in the browser | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1106) |
| R8.3 | The 'Devlog' page has the posts of the devlog on itch.io, newest first | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1113) |
| R8.4 | The visitors of each page are counted with GoatCounter, without using cookies | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1121) |
| R8.5 | The website has a page called 'Screenshots', which shows screenshots of new features in later releases | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1128), [2](screenshots/DasWahreSchlagerfest_5_1.png) |
| R8.6 | The website of the game matches the theme of the game and uses in-game sprites as elements of that theme | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1145), [2](screenshots/website.png) |
| R8.7 | Upon each release, a devlog post is published on itch.io and shown on the 'Devlog' page | Done | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/blob/main/das_wahre_schlagerfest_test.cpp#L1165) |
| R8.8 | Upon a new release, the devlog post is posted to LinkedIn | To do | [1](https://github.com/richelbilderbeek/das_wahre_schlagerfest/issues/6) |

<!-- markdownlint-enable MD013 -->
