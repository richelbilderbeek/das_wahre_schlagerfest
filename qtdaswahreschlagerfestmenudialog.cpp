#include "qtdaswahreschlagerfestmenudialog.h"

#include <QKeyEvent>
#include <QMessageBox>
#include <QPushButton>
#include <QScreen>
#include <QTimer>

#include "daswahreschlagerfestmenudialog.h"
#include "qtdaswahreschlagerfestwidget.h"
#include "ui_qtdaswahreschlagerfestmenudialog.h"

ribi::dws::QtMenuDialog::QtMenuDialog(QWidget *parent)
  : QDialog(parent),
    ui(std::make_unique<Ui::QtDwsMenuDialog>()),
    m_is_button_held{false}
{
  ui->setupUi(this);

  #ifdef Q_OS_WASM
  //A web page cannot be quit
  ui->button_quit->hide();
  #endif // Q_OS_WASM

  //Timer for checking the joystick input
  QTimer * const timer{std::make_unique<QTimer>(this).release()};
  QObject::connect(timer, &QTimer::timeout, this, [this]() { OnJoystick(ReadJoystick()); });
  timer->start(100);
}

//Defined here, as only here the complete type of the user interface is known
ribi::dws::QtMenuDialog::~QtMenuDialog() = default;

void ribi::dws::QtMenuDialog::keyPressEvent(QKeyEvent * e)
{
  if (e->key() == Qt::Key_Escape)
  {
    #ifndef Q_OS_WASM
    close();
    #endif // Q_OS_WASM
    return;
  }
  QDialog::keyPressEvent(e);
}

void ribi::dws::QtMenuDialog::on_button_start_clicked()
{
  //Not modal and without exec(), as that blocks the WebAssembly version
  QtDwsWidget * const d{std::make_unique<QtDwsWidget>().release()};
  d->setAttribute(Qt::WA_DeleteOnClose);
  QObject::connect(d, &QtDwsWidget::closed, this, &QtMenuDialog::ShowMenu);
  hide();
  #ifdef Q_OS_WASM
  d->showFullScreen();
  #else
  d->resize(d->sizeHint());
  d->move(screen()->availableGeometry().center() - d->rect().center());
  d->show();
  #endif // Q_OS_WASM
  d->setFocus();
}

void ribi::dws::QtMenuDialog::ShowMenu()
{
  #ifdef Q_OS_WASM
  showFullScreen();
  #else
  show();
  #endif // Q_OS_WASM
  ui->button_start->setFocus();
}

void ribi::dws::QtMenuDialog::on_button_about_clicked()
{
  //open instead of exec, as exec blocks the WebAssembly version
  QMessageBox * const d{std::make_unique<QMessageBox>(this).release()};
  d->setAttribute(Qt::WA_DeleteOnClose);
  d->setWindowTitle("About");
  d->setText(QString::fromStdString(MenuDialog().GetAbout()));
  //Do not inherit the large font of the menu buttons
  d->setStyleSheet(
    "QLabel { color: black; }"
    "QPushButton, QPushButton:focus {"
    "  font: 16px; color: black; background-color: white;"
    "  border: 1px solid black; padding: 4px 16px;"
    "}"
  );
  d->open();
}

void ribi::dws::QtMenuDialog::OnJoystick(const Joystick& joystick)
{
  //A button that is held counts once, else it would start and quit a game again and again
  const bool is_pressed{joystick.is_button_pressed && !m_is_button_held};
  m_is_button_held = joystick.is_button_pressed;

  //During a game, the joystick controls the game
  if (!isVisible()) return;
  if (joystick.y > min_joystick_move) focusNextChild();
  if (joystick.y < -min_joystick_move) focusPreviousChild();
  if (is_pressed)
  {
    for (QPushButton * const button: { ui->button_start, ui->button_about, ui->button_quit })
    {
      if (button->hasFocus())
      {
        button->click();
        return;
      }
    }
  }
}

void ribi::dws::QtMenuDialog::on_button_quit_clicked()
{
  close();
}
