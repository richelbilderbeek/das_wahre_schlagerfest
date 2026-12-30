#include "daswahreschlagerfestmenudialog.h"

#include <iostream>
#include <sstream>

#include "daswahreschlagerfestterminal.h"
#include "daswahreschlagerfestwidget.h"

int ribi::dws::MenuDialog::Execute(const std::vector<std::string>& args) const
{
  const int argc = static_cast<int>(args.size());
  if (argc != 2)
  {
    std::cout << GetHelp() << '\n';
    return argc == 1 ? 0 : 1;
  }
  const std::string& arg = args[1];
  if (arg == "-h" || arg == "--help")
  {
    std::cout << GetHelp() << '\n';
    return 0;
  }
  if (arg == "-v" || arg == "--version")
  {
    std::cout << GetVersion() << '\n';
    return 0;
  }
  const bool is_demo = arg == "-d" || arg == "--demo";
  const bool is_play = arg == "-p" || arg == "--play";
  if (!is_demo && !is_play)
  {
    std::cout << GetHelp() << '\n';
    return 1;
  }
  Terminal terminal;
  if (is_demo) terminal.SetAutoPlay(100);
  Widget w(&terminal);
  terminal.Execute(w);
  return 0;
}

std::string ribi::dws::MenuDialog::GetAbout() const
{
  std::stringstream s;
  s << "Das Wahre Schlagerfest, a truly fun game\n"
    << "Version " << GetVersion() << "\n"
    << "Copyright 2003-2026 Richel Bilderbeek\n"
    << "https://richelbilderbeek.github.io/das_wahre_schlagerfest/\n"
    << "Licensed under the GNU General Public License, version 3 or later";
  return s.str();
}

std::string ribi::dws::MenuDialog::GetHelp() const
{
  return
    "Das Wahre Schlagerfest, a truly fun game\n"
    "\n"
    "Options:\n"
    "  -d, --demo     See a demo\n"
    "  -h, --help     Show this help\n"
    "  -p, --play     Play the game\n"
    "  -v, --version  Show the version";
}

std::string ribi::dws::MenuDialog::GetVersion() const
{
  return "5.1";
}
