#include "daswahreschlagerfestterminal.h"

#include <iostream>
#include <sstream>

#include <boost/test/unit_test.hpp>

#include "daswahreschlagerfestmenudialog.h"
#include "daswahreschlagerfestwidget.h"

using namespace ribi::dws;

namespace {

///Lets std::cin read from a string and collects std::cout
struct Console
{
  explicit Console(const std::string& input = "")
    : m_in(input),
      m_old_in{std::cin.rdbuf(m_in.rdbuf())},
      m_old_out{std::cout.rdbuf(m_out.rdbuf())}
  {
  }
  ~Console()
  {
    std::cin.rdbuf(m_old_in);
    std::cin.clear();
    std::cout.rdbuf(m_old_out);
  }
  std::string GetOutput() const { return m_out.str(); }

  private:
  std::istringstream m_in;
  std::ostringstream m_out;
  std::streambuf * const m_old_in;
  std::streambuf * const m_old_out;
};

} //~namespace

BOOST_AUTO_TEST_CASE(dws_terminal_reads_keys)
{
  //Unknown keys are ignored, the end of input quits
  Console console("xsadq");
  Terminal t;
  BOOST_CHECK(t.RequestKey() == Key::down);
  BOOST_CHECK(t.RequestKey() == Key::left);
  BOOST_CHECK(t.RequestKey() == Key::right);
  BOOST_CHECK(t.RequestKey() == Key::quit);
  BOOST_CHECK(t.RequestKey() == Key::quit);
}

BOOST_AUTO_TEST_CASE(dws_terminal_shows_the_board)
{
  Console console;
  Terminal t;
  Widget w(&t, 3, 2);
  t.DoDisplay(w);
  BOOST_CHECK(console.GetOutput().find("...") != std::string::npos);
}

BOOST_AUTO_TEST_CASE(dws_terminal_demo_plays_until_game_over)
{
  Console console;
  Terminal t;
  t.SetAutoPlay(true);
  Widget w(&t, 3, 3);
  t.Execute(w);
  BOOST_CHECK(w.IsGameOver());
  BOOST_CHECK(console.GetOutput().find("Game over") != std::string::npos);
}

BOOST_AUTO_TEST_CASE(dws_menu_dialog_handles_arguments)
{
  const MenuDialog d;
  {
    Console console;
    BOOST_CHECK_EQUAL(d.Execute({"dws"}), 0);
    BOOST_CHECK(console.GetOutput().find("Options") != std::string::npos);
  }
  {
    Console console;
    BOOST_CHECK_EQUAL(d.Execute({"dws", "-a", "-b"}), 1);
    BOOST_CHECK_EQUAL(d.Execute({"dws", "--nonsense"}), 1);
    BOOST_CHECK_EQUAL(d.Execute({"dws", "--help"}), 0);
  }
  {
    Console console;
    BOOST_CHECK_EQUAL(d.Execute({"dws", "--version"}), 0);
    BOOST_CHECK_EQUAL(console.GetOutput(), d.GetVersion() + "\n");
  }
  {
    //The player quits at once
    Console console("q");
    BOOST_CHECK_EQUAL(d.Execute({"dws", "--play"}), 0);
    BOOST_CHECK(console.GetOutput().find("Game over") == std::string::npos);
  }
  BOOST_CHECK(d.GetAbout().find(d.GetVersion()) != std::string::npos);
}
