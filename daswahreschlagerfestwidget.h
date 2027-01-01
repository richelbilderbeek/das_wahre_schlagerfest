#ifndef DASWAHRESCHLAGERFESTWIDGET_H
#define DASWAHRESCHLAGERFESTWIDGET_H

#include <string>
#include <vector>

#include "daswahreschlagerfestkey.h"
#include "daswahreschlagerfestcursor.h"


namespace ribi {
namespace dws {

struct Display;

///Widget contains the game logic of Das Wahre Schlagerfest
struct Widget
{
  Widget(
    Display * const display,
    const int width = 9,
    const int height = 5
  );
  Widget(const Widget&) = delete;
  Widget& operator=(const Widget&) = delete;

  void DoDisplay() const;

  ///Obtain the cursor
  const Cursor& GetCursor() const { return m_cursor; }

  ///What to tell a player that has filled the board, which should be impossible
  static std::string GetInvitation();

  ///Obtain the Y-X ordered tiles, without the cursor
  const std::vector<std::vector<Tile> >& GetTiles() const { return m_v; }

  ///Is there no room left for a new tile?
  bool IsGameOver() const noexcept { return m_is_game_over; }

  ///Respond to the user pressing a key
  void PressKey(const ribi::dws::Key key);

  void SetDisplay(Display * const display);

  ///Set the Y-X ordered tiles, which must keep the size of the board
  void SetTiles(const std::vector<std::vector<Tile>>& tiles);

  private:
  ///The cursor
  Cursor m_cursor;

  ///The display of the game, can be console, GUI or NDS
  mutable Display * m_display;

  ///Is there no room left for a new tile?
  bool m_is_game_over;

  ///The Y-X ordered tiles
  std::vector<std::vector<Tile>> m_v;

  //Check for three in a rows
  void CheckThree();

  ///Count the tiles of this type, without the cursor
  int CountTiles(const Tile tile) const;

  ///Can a new tile enter the board at this column?
  bool CanPlaceCursor(const int x) const;
};

} //~namespace dws
} //~namespace ribi

#endif // DASWAHRESCHLAGERFESTWIDGET_H
