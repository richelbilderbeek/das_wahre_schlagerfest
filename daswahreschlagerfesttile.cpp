#include "daswahreschlagerfesttile.h"

#include <cassert>

char ribi::dws::ToChar(const Tile& tile)
{
  switch (tile)
  {
    case Tile::beer     : return 'V';
    case Tile::bratwurst: return 'U';
    default: break;
  }
  assert(tile == Tile::empty);
  return '.';
}
