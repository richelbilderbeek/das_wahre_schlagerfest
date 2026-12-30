#include <cstdlib>
#include <ctime>

#include <QApplication>
#include <QIcon>

#include "qtdaswahreschlagerfestmenudialog.h"

int main(int argc, char *argv[])
{
  //Each game has different tiles
  std::srand(static_cast<unsigned int>(std::time(nullptr)));
  QApplication a(argc, argv);
  a.setWindowIcon(QIcon(":/images/DasWahreSchlagerfestBeer.png"));
  ribi::dws::QtMenuDialog w;
  w.ShowMenu();
  return a.exec();
}
