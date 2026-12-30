#ifndef DASWAHRESCHLAGERFESTTERMINAL_H
#define DASWAHRESCHLAGERFESTTERMINAL_H

#include "daswahreschlagerfestdisplay.h"
#include "daswahreschlagerfestkey.h"

namespace ribi {
namespace dws {

struct Terminal : public Display
{
  Terminal();
  void DoDisplay(const Widget& widget) override;
  void OnChanged(const Widget& widget) override;

  ///Play the game until the user quits or the game is over
  void Execute(Widget& widget);

  ribi::dws::Key RequestKey();
  ///Let the computer do this number of moves, after which it quits.
  ///Without this, it would play forever, as this game is hard to lose
  void SetAutoPlay(const int n_moves) noexcept { m_auto_play = true; m_n_moves_left = n_moves; }

  private:
  bool m_auto_play;
  int m_n_moves_left;
};

} //~namespace dws
} //~namespace ribi

#endif // DASWAHRESCHLAGERFESTTERMINAL_H
