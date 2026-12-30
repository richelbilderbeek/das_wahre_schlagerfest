#ifndef DASWAHRESCHLAGERFESTJOYSTICK_H
#define DASWAHRESCHLAGERFESTJOYSTICK_H

namespace ribi {
namespace dws {

///What a player does with a joystick
struct Joystick
{
  ///From -100.0 (left) to 100.0 (right)
  double x{0.0};

  ///From -100.0 (up) to 100.0 (down)
  double y{0.0};

  bool is_button_pressed{false};
};

///From this value on, the player moves the joystick in that direction
const double min_joystick_move{50.0};

///Read the first joystick.
///Without a joystick, or without joystick support, it is at rest
Joystick ReadJoystick();

} //~namespace dws
} //~namespace ribi

#endif // DASWAHRESCHLAGERFESTJOYSTICK_H
