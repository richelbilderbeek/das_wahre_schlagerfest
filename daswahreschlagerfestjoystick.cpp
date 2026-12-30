#include "daswahreschlagerfestjoystick.h"

#ifdef USE_SFML_FOR_JOYSTICK_SUPPORT
#include <SFML/Window/Joystick.hpp>
#endif // USE_SFML_FOR_JOYSTICK_SUPPORT

ribi::dws::Joystick ribi::dws::ReadJoystick()
{
  Joystick joystick;
  #ifdef USE_SFML_FOR_JOYSTICK_SUPPORT
  //SFML gives zeroes and false if there is no joystick
  sf::Joystick::update();
  joystick.x = static_cast<double>(sf::Joystick::getAxisPosition(0, sf::Joystick::Axis::X));
  joystick.y = static_cast<double>(sf::Joystick::getAxisPosition(0, sf::Joystick::Axis::Y));
  joystick.is_button_pressed = sf::Joystick::isButtonPressed(0, 0);
  #endif // USE_SFML_FOR_JOYSTICK_SUPPORT
  return joystick;
}
