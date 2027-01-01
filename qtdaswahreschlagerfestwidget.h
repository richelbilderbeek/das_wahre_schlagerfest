#ifndef QTDASWAHRESCHLAGERFESTWIDGET_H
#define QTDASWAHRESCHLAGERFESTWIDGET_H

#include <memory>

#include <QPixmap>
#include <QWidget>

#include "daswahreschlagerfestdisplay.h"
#include "daswahreschlagerfestjoystick.h"
#include "daswahreschlagerfesttile.h"
#include "daswahreschlagerfestwidget.h"

namespace ribi {
namespace dws {

///The game on screen. Responds to events, instead of waiting for keys
///in a loop, as a loop would block the web browser in the WebAssembly version
class QtDwsWidget : public QWidget, public ribi::dws::Display
{
  Q_OBJECT

public:
  explicit QtDwsWidget(const int n_columns = 9, const int n_rows = 5);
  QtDwsWidget(const QtDwsWidget&) = delete;
  QtDwsWidget& operator=(const QtDwsWidget&) = delete;

  void DoDisplay(const Widget& widget) override;
  void OnChanged(const Widget& widget) override;

  const Widget& GetGame() const noexcept { return m_game; }

  ///Respond to the joystick, called ten times per second
  void OnJoystick(const Joystick& joystick);

  ///The size at which the tiles are shown at their original size
  QSize sizeHint() const override;

signals:
  ///The window is closing: the game has ended or the user quit
  void closed();

protected:
  void closeEvent(QCloseEvent *) override;
  void keyPressEvent(QKeyEvent *) override;
  void paintEvent(QPaintEvent *) override;

private:
  const QPixmap m_beer;
  const QPixmap m_bratwurst;
  const QPixmap m_empty;

  ///The game logic
  Widget m_game;

  ///Was the button of the joystick pressed at the previous check?
  bool m_is_button_held;

  ///Draw a tile at a square of the board.
  ///A beer and a bratwurst have a black border, an empty square has none
  void DrawTile(QPainter& painter, const int x, const int y, const Tile& tile) const;

  ///Obtain the pixmap for this tile
  const QPixmap& GetPixmap(const Tile& tile) const noexcept;

  ///Respond to a key, either from a keyboard or a joystick
  void Press(const Key key);
};

} //~namespace dws
} //~namespace ribi


#endif // QTDASWAHRESCHLAGERFESTWIDGET_H
