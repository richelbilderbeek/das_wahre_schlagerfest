#include "daswahreschlagerfesttile.h"

char ribi::dws::ToChar(const Tile& tile)
{
  return ".VU"[static_cast<int>(tile)];
}
