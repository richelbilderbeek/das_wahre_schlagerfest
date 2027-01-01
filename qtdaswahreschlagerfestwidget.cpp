#include "qtdaswahreschlagerfestwidget.h"

#include <algorithm>
#include <cassert>

#include <QCloseEvent>
#include <QKeyEvent>
#include <QPainter>
#include <QTimer>

ribi::dws::QtDwsWidget::QtDwsWidget(const int n_columns, const int n_rows)
  : QWidget(),
    m_beer(":/images/DasWahreSchlagerfestBeer.png"),
    m_bratwurst(":/images/DasWahreSchlagerfestBratwurst.png"),
    m_empty(":/images/DasWahreSchlagerfestSmiley.png"),
    m_game(this, n_columns, n_rows),
    //The button that has started the game may still be pressed
    m_is_button_held{true}
{
  assert(m_beer.width() == 102);
  assert(m_bratwurst.width() == 102);
  assert(m_empty.width() == 102);

  setFocusPolicy(Qt::StrongFocus);
  setWindowTitle("Das Wahre Schlagerfest");

  //Timer for checking the joystick input
  QTimer * const timer{std::make_unique<QTimer>(this).release()};
  QObject::connect(timer, &QTimer::timeout, this, [this]() { OnJoystick(ReadJoystick()); });
  timer->start(100);
}

void ribi::dws::QtDwsWidget::closeEvent(QCloseEvent * e)
{
  emit closed();
  QWidget::closeEvent(e);
}

void ribi::dws::QtDwsWidget::DoDisplay(const Widget& /* widget */)
{
  update();
}

void ribi::dws::QtDwsWidget::DrawTile(QPainter& painter, const int x, const int y, const Tile& tile) const
{
  const int tile_size = m_beer.width();
  const QRect square(x * tile_size, y * tile_size, tile_size, tile_size);
  if (tile == Tile::empty)
  {
    painter.drawPixmap(square.topLeft(), GetPixmap(tile));
    return;
  }
  //A black border shows that this is a block
  const int border_width = 4;
  const QRect inside = square.adjusted(border_width, border_width, -border_width, -border_width);
  painter.fillRect(square, Qt::black);
  painter.drawPixmap(inside, GetPixmap(tile), inside.translated(-square.topLeft()));
}

const QPixmap& ribi::dws::QtDwsWidget::GetPixmap(const Tile& tile) const noexcept
{
  if (tile == Tile::beer) return m_beer;
  if (tile == Tile::bratwurst) return m_bratwurst;
  return m_empty;
}

void ribi::dws::QtDwsWidget::keyPressEvent(QKeyEvent * e)
{
  if (e->key() == Qt::Key_Right) Press(Key::right);
  else if (e->key() == Qt::Key_Down) Press(Key::down);
  else if (e->key() == Qt::Key_Left) Press(Key::left);
  else if (e->key() == Qt::Key_Escape) close();
  //When the game is over, any other key returns to the menu,
  //so that a player still holding an arrow key sees the game is over
  else if (m_game.IsGameOver()) close();
}

void ribi::dws::QtDwsWidget::OnChanged(const Widget& /* widget */)
{
  update();
}

void ribi::dws::QtDwsWidget::OnJoystick(const Joystick& joystick)
{
  const bool is_pressed{joystick.is_button_pressed && !m_is_button_held};
  m_is_button_held = joystick.is_button_pressed;
  if (is_pressed)
  {
    close();
    return;
  }
  if (joystick.x < -min_joystick_move) Press(Key::left);
  if (joystick.x > min_joystick_move) Press(Key::right);
  if (joystick.y > min_joystick_move) Press(Key::down);
}

void ribi::dws::QtDwsWidget::paintEvent(QPaintEvent *)
{
  QPainter painter(this);
  painter.fillRect(rect(),Qt::black);
  painter.setRenderHint(QPainter::SmoothPixmapTransform);

  //Fit the board in the window, as the WebAssembly version
  //has as much room as the web page gives it
  const std::vector<std::vector<Tile>>& v = m_game.GetTiles();
  const int rows = static_cast<int>(v.size());
  const int cols = static_cast<int>(v[0].size());
  const int tile_size = m_beer.width();
  const double scale = std::min(
    static_cast<double>(width()) / (cols * tile_size),
    static_cast<double>(height()) / (rows * tile_size)
  );
  painter.translate(
    (width() - (cols * tile_size * scale)) / 2.0,
    (height() - (rows * tile_size * scale)) / 2.0
  );
  painter.scale(scale,scale);

  for (int y=0; y!=rows; ++y)
  {
    for (int x=0; x!=cols; ++x)
    {
      DrawTile(painter, x, y, v[y][x]);
    }
  }

  const QRect board(0, 0, cols * tile_size, rows * tile_size);
  if (m_game.IsGameOver())
  {
    painter.fillRect(board,QColor(0,0,0,200));
    QFont font = painter.font();
    font.setPixelSize(std::min(tile_size, board.width() / 6));
    font.setBold(true);
    painter.setFont(font);
    painter.setPen(Qt::yellow);
    const QRect top(0, 0, board.width(), board.height() / 2);
    painter.drawText(top,Qt::AlignCenter,"Game Won");
    //Small enough to fit the link
    font.setPixelSize(board.width() / 40);
    painter.setFont(font);
    painter.setPen(Qt::white);
    painter.drawText(top.translated(0, top.height()),Qt::AlignHCenter | Qt::AlignTop,QString::fromStdString(Widget::GetInvitation()));
    return;
  }
  const Cursor& cursor = m_game.GetCursor();
  DrawTile(painter, cursor.x, cursor.y, cursor.tile);
}

void ribi::dws::QtDwsWidget::Press(const Key key)
{
  m_game.PressKey(key);
}

QSize ribi::dws::QtDwsWidget::sizeHint() const
{
  const std::vector<std::vector<Tile>>& v = m_game.GetTiles();
  return QSize(
    static_cast<int>(v[0].size()) * m_beer.width(),
    static_cast<int>(v.size()) * m_beer.height()
  );
}
