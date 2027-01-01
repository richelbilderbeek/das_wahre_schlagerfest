#!/usr/bin/env python3
"""Play the WebAssembly game on the 'Play' page of a built website.

Usage: test_play_page.py <URL of the play page>

The game must show its menu. After clicking 'Start', the board must be
empty except for the first tile. This tile must be moved by the arrow keys.
After pressing Escape, the menu must be shown again.
"""
import sys
import time

import cv2
import numpy
from playwright.sync_api import sync_playwright

TIMEOUT_SECS = 60
TILE_SIZE = 102
N_COLUMNS = 9
N_ROWS = 5
SPRITES = {name: cv2.imread(f"DasWahreSchlagerfest{name}.png")
           for name in ("Beer", "Bratwurst", "Smiley")}

# On the board, a beer and a bratwurst have a black border
BORDER_WIDTH = 4
SQUARES = {name: sprite.copy() for name, sprite in SPRITES.items()}
for block in ("Beer", "Bratwurst"):
    SQUARES[block][:] = 0
    inside = slice(BORDER_WIDTH, -BORDER_WIDTH)
    SQUARES[block][inside, inside] = SPRITES[block][inside, inside]
# How different an image may be, on average, per pixel
MAX_DIFFERENCE = 20


def get_difference(a, b):
    return numpy.abs(a.astype(int) - b.astype(int)).mean()


def find_menu(shot):
    """Get the place of the beer in the menu, None if there is no menu."""
    diff = cv2.matchTemplate(shot, SPRITES["Beer"], cv2.TM_SQDIFF_NORMED)
    value, _, place, _ = cv2.minMaxLoc(diff)
    is_menu = value < 0.02 and read_board(shot) is None
    return place if is_menu else None


def read_board(shot):
    """Get the squares that are not empty, None if there is no board."""
    height, width = shot.shape[:2]
    # The board fits in the middle of the page
    size = min(width / N_COLUMNS, height / N_ROWS)
    left = (width - N_COLUMNS * size) / 2
    top = (height - N_ROWS * size) / 2
    tiles = {}
    for row in range(N_ROWS):
        for column in range(N_COLUMNS):
            x = round(left + column * size)
            y = round(top + row * size)
            square = shot[y:y + int(size), x:x + int(size)]
            square = cv2.resize(square, (TILE_SIZE, TILE_SIZE),
                                interpolation=cv2.INTER_AREA)
            differences = {name: get_difference(square, sprite)
                           for name, sprite in SQUARES.items()}
            name = min(differences, key=differences.get)
            if differences[name] > MAX_DIFFERENCE:
                return None
            if name != "Smiley":
                tiles[(column, row)] = name
    return tiles


def main():
    url = sys.argv[1]
    errors = []
    with sync_playwright() as playwright:
        browser = playwright.chromium.launch()
        page = browser.new_page(viewport={"width": 1280, "height": 900})
        page.on("pageerror", lambda error: errors.append(str(error)))
        page.on("console", lambda m: print(f"console: {m.text}"))
        page.goto(url)
        frame = page.locator("iframe")

        def screenshot():
            data = numpy.frombuffer(frame.screenshot(), numpy.uint8)
            return cv2.imdecode(data, cv2.IMREAD_COLOR)

        def wait_for(what, read, is_good):
            print(f"Waiting for {what}")
            deadline = time.time() + TIMEOUT_SECS
            value = read(screenshot())
            while time.time() < deadline and not is_good(value):
                time.sleep(0.2)
                value = read(screenshot())
            assert is_good(value), f"No {what}, but {value}"
            return value

        def wait_for_tiles(*places):
            return wait_for(f"tiles at {places}", read_board,
                            lambda t: t is not None and set(t) == set(places))

        def wait_for_menu():
            return wait_for("the menu", find_menu, lambda p: p is not None)

        x, y = wait_for_menu()
        assert not errors, errors
        print("Clicking 'Start', which is right of the beer")
        frame.click(position={"x": x + TILE_SIZE + 60, "y": y + 51})
        tiles = wait_for_tiles((4, 0))
        assert tiles[(4, 0)] == "Beer", tiles
        page.keyboard.press("ArrowLeft")
        wait_for_tiles((3, 0))
        page.keyboard.press("ArrowLeft")
        wait_for_tiles((2, 0))
        page.keyboard.press("ArrowRight")
        wait_for_tiles((3, 0))
        for row in range(1, N_ROWS):
            page.keyboard.press("ArrowDown")
            wait_for_tiles((3, row))
        # The tile stays there, a new tile appears at the top
        page.keyboard.press("ArrowDown")
        wait_for_tiles((3, N_ROWS - 1), (4, 0))
        page.keyboard.press("Escape")
        wait_for_menu()
        assert not errors, errors
        browser.close()
    print("OK: the game can be played")


if __name__ == "__main__":
    main()
