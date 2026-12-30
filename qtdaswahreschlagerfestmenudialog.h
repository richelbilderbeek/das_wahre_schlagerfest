#ifndef QTDASWAHRESCHLAGERFESTMENUDIALOG_H
#define QTDASWAHRESCHLAGERFESTMENUDIALOG_H

#include <memory>

#include <QDialog>

#include "daswahreschlagerfestjoystick.h"

namespace Ui {
  class QtDwsMenuDialog;
}

namespace ribi {
namespace dws {

class QtMenuDialog : public QDialog
{
  Q_OBJECT

public:
  explicit QtMenuDialog(QWidget *parent = nullptr);
  QtMenuDialog(const QtMenuDialog&) = delete;
  QtMenuDialog& operator=(const QtMenuDialog&) = delete;
  ~QtMenuDialog();

  ///Show the menu, in the way that suits the platform
  void ShowMenu();

  ///Respond to the joystick, called ten times per second
  void OnJoystick(const Joystick& joystick);

private slots:
  void on_button_start_clicked();
  void on_button_about_clicked();
  void on_button_quit_clicked();

protected:
  void keyPressEvent(QKeyEvent *) override;

private:
  std::unique_ptr<Ui::QtDwsMenuDialog> ui;

  ///Was the button of the joystick pressed at the previous check?
  bool m_is_button_held;
};

} //~namespace dws
} //~namespace ribi

#endif // QTDASWAHRESCHLAGERFESTMENUDIALOG_H
