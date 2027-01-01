#include "daswahreschlagerfestterminal.h"

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <string>
#include "daswahreschlagerfestwidget.h"

ribi::dws::Terminal::Terminal()
  : m_auto_play{false},
    m_n_moves_left{0}
{

}

void ribi::dws::Terminal::DoDisplay(const Widget& widget)
{

  const int n_rows = static_cast<int>(widget.GetTiles().size());
  assert(n_rows > 0);
  const int n_cols = static_cast<int>(widget.GetTiles()[0].size());
  assert(n_cols > 0);

  for (int row=0; row!=n_rows; ++row)
  {
    std::string line(n_cols,' ');
    for (int col=0; col!=n_cols; ++col)
    {
      Tile tile = widget.GetTiles()[row][col];
      const auto cursor = widget.GetCursor();
      if (col == cursor.x && row == cursor.y) { tile = cursor.tile; }
      line[col] = ToChar(tile);
    }
    std::cout << line << '\n';
  }
  std::cout << std::endl;
}

void ribi::dws::Terminal::Execute(Widget& widget)
{
  while (!widget.IsGameOver())
  {
    widget.DoDisplay();
    const ribi::dws::Key key = RequestKey();
    if (key == ribi::dws::Key::quit) return;
    widget.PressKey(key);
  }
  widget.DoDisplay();
  std::cout << "Game Won\n" << Widget::GetInvitation() << std::endl;
}

void ribi::dws::Terminal::OnChanged(const Widget& /* widget */)
{
  //Display(widget);
}

ribi::dws::Key ribi::dws::Terminal::RequestKey()
{
  if (m_auto_play)
  {
    if (m_n_moves_left == 0) return Key::quit;
    --m_n_moves_left;
    //Prefer downwards
    const Key keys[] = { Key::down, Key::down, Key::left, Key::right };
    return keys[(std::rand() >> 4) % 4];
  }
  char c = '\0';
  while (std::cin >> c)
  {
    if (c == 's') return Key::down;
    if (c == 'a') return Key::left;
    if (c == 'd') return Key::right;
    if (c == 'q') return Key::quit;
  }
  //End of input
  return Key::quit;
}
