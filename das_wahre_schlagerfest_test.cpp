// The test of each requirement of Das Wahre Schlagerfest, see docs/requirements.md
#include <QtTest>

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>

#include <QDir>
#include <QFile>
#include <QImage>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>

#include "daswahreschlagerfestjoystick.h"
#include "daswahreschlagerfestmenudialog.h"
#include "daswahreschlagerfestterminal.h"
#include "daswahreschlagerfestwidget.h"
#include "qtdaswahreschlagerfestmenudialog.h"
#include "qtdaswahreschlagerfestwidget.h"

using namespace ribi::dws;

namespace {

/// Read a file in the repository, found from the current folder
QByteArray read_bytes(const QString& filename)
{
  QDir folder{QDir::current()};
  while (!folder.exists("docs/requirements.md"))
  {
    if (!folder.cdUp()) throw std::runtime_error("Run in the repository");
  }
  QFile file{folder.filePath(filename)};
  if (!file.open(QIODevice::ReadOnly))
  {
    throw std::runtime_error("Cannot read " + filename.toStdString());
  }
  return file.readAll();
}

/// Read a text file in the repository
QString read(const QString& filename) { return QString::fromUtf8(read_bytes(filename)); }

/// A row in a table of requirements
struct requirement
{
  QString id;
  QString text;
  QString status;
  QString proof;
};

QList<requirement> read_requirements()
{
  QList<requirement> requirements;
  const QRegularExpression row(R"(^\| (R\d\S*) \| (.*) \| ([^|]*) \| ([^|]*) \|$)");
  for (const QString& line: read("docs/requirements.md").split('\n'))
  {
    const auto match = row.match(line);
    if (match.hasMatch())
    {
      requirements.push_back(
        {match.captured(1), match.captured(2), match.captured(3), match.captured(4)}
      );
    }
  }
  return requirements;
}

/// All first captures of a regular expression in a text
QStringList find_all(const QString& text, const QString& pattern)
{
  QStringList found;
  const QRegularExpression regex(pattern, QRegularExpression::MultilineOption);
  for (const auto& match: regex.globalMatch(text)) found << match.captured(1);
  return found;
}

/// The section headings, without '## '
QStringList read_headings()
{
  return find_all(read("docs/requirements.md"), "^## (.*)$");
}

/// The requirements that cannot be tested by code, for example because these are
/// a matter of taste. These have another kind of proof, such as a closed GitHub issue
const std::set<QString> untestable_requirements{"R2.4"};

/// Where a requirement is tested, as 'filename#Lline'
std::multimap<QString, QString> find_requirement_tests()
{
  std::multimap<QString, QString> tests;
  const QRegularExpression documentation(R"(^ */// Tests (R[\d.]*\d): )");
  const QStringList lines{read("das_wahre_schlagerfest_test.cpp").split('\n')};
  for (int i = 0; i != lines.size(); ++i)
  {
    const auto match = documentation.match(lines[i]);
    if (match.hasMatch())
    {
      tests.insert({match.captured(1), "das_wahre_schlagerfest_test.cpp#L" + QString::number(i + 1)});
    }
  }
  return tests;
}

using Tiles = std::vector<std::vector<Tile>>;

const Tile e{Tile::empty};
const Tile b{Tile::beer};
const Tile w{Tile::bratwurst};

/// Shows nothing, counts the changes
struct TestDisplay final : public ribi::dws::Display
{
  void DoDisplay(const Widget&) override {}
  void OnChanged(const Widget&) override { ++m_n_changes; }
  int m_n_changes{0};
};

/// Lets std::cin read from a string and collects std::cout
class Console
{
public:
  explicit Console(const std::string& input = "")
    : m_in(input),
      m_old_in{std::cin.rdbuf(m_in.rdbuf())},
      m_old_out{std::cout.rdbuf(m_out.rdbuf())}
  {
    std::cin.clear();
  }
  Console(const Console&) = delete;
  Console& operator=(const Console&) = delete;
  ~Console()
  {
    std::cin.rdbuf(m_old_in);
    std::cin.clear();
    std::cout.rdbuf(m_old_out);
  }
  QString GetOutput() const { return QString::fromStdString(m_out.str()); }

private:
  std::istringstream m_in;
  std::ostringstream m_out;
  std::streambuf * const m_old_in;
  std::streambuf * const m_old_out;
};

void press(Widget& game, const Key key, const int n = 1)
{
  for (int i = 0; i != n; ++i) game.PressKey(key);
}

/// The window of the game, nullptr if there is none
QtDwsWidget * find_game()
{
  for (QWidget * const widget: QApplication::topLevelWidgets())
  {
    QtDwsWidget * const game{qobject_cast<QtDwsWidget *>(widget)};
    if (game && game->isVisible()) return game;
  }
  return nullptr;
}

QPushButton& get_button(const QtMenuDialog& menu, const QString& name)
{
  return *menu.findChild<QPushButton *>("button_" + name);
}

QImage get_sprite(const QString& name)
{
  const QImage image{":/images/DasWahreSchlagerfest" + name + ".png"};
  if (image.isNull()) throw std::runtime_error("No image " + name.toStdString());
  return image.convertToFormat(QImage::Format_RGB32);
}

/// What a square of the board looks like, for a board at its original size
QImage get_square(QtDwsWidget& game, const int x, const int y)
{
  game.resize(game.sizeHint());
  return game.grab(QRect(x * 102, y * 102, 102, 102)).toImage().convertToFormat(QImage::Format_RGB32);
}

/// The width of the border of a beer and a bratwurst, in pixels, at the original size
const int border_width{4};

/// The part of a square that is within the border of a beer and a bratwurst
QImage get_inside(const QImage& square)
{
  return square.copy(square.rect().adjusted(border_width, border_width, -border_width, -border_width));
}

} // namespace

class das_wahre_schlagerfest_test : public QObject
{
  Q_OBJECT

private slots:

  void game_over_on_full_board()
  {
    // Three in a row is impossible on this board,
    // so it fills up after two tiles in the bottom row
    TestDisplay display;
    Widget game(&display, 2, 2);
    press(game, Key::down, 2);
    QVERIFY(!game.IsGameOver());
    press(game, Key::down, 2);
    QVERIFY(game.IsGameOver());
    // Keys are ignored after that
    const int n_changes{display.m_n_changes};
    for (const Key key: { Key::left, Key::right, Key::down }) press(game, key);
    QCOMPARE(display.m_n_changes, n_changes);
  }

  void new_tile_looks_for_another_spot()
  {
    TestDisplay display;
    Widget game(&display, 5, 2);
    // The tile lands in the middle, where there is no room for a new tile
    press(game, Key::down, 2);
    QVERIFY(game.GetCursor().x != 2);
    QCOMPARE(game.GetCursor().y, 0);
  }

  void computer_plays_many_games()
  {
    std::srand(42);
    const Console console;
    int n_game_over{0};
    for (int i = 0; i != 500; ++i)
    {
      Terminal terminal;
      terminal.SetAutoPlay(200);
      Widget game(&terminal, 1 + (i % 9), 2 + (i / 9 % 4));
      terminal.Execute(game);
      n_game_over += game.IsGameOver();
      // No tiles float
      const Tiles& tiles{game.GetTiles()};
      for (std::size_t y = 1; y != tiles.size(); ++y)
      {
        for (std::size_t x = 0; x != tiles[y].size(); ++x) QVERIFY(tiles[y - 1][x] == e || tiles[y][x] != e);
      }
    }
    QVERIFY(n_game_over > 0);
    QVERIFY(console.GetOutput().contains("Game Won"));
    QVERIFY(console.GetOutput().contains(QString::fromStdString(Widget::GetInvitation())));
  }

  void display_can_be_changed()
  {
    TestDisplay display;
    Widget game(&display);
    const Console console;
    Terminal terminal;
    game.SetDisplay(&terminal);
    QVERIFY(console.GetOutput().contains("....V...."));
    // The quit key is handled by the caller
    press(game, Key::quit);
    QCOMPARE(game.GetCursor().x, 4);
    QCOMPARE(display.m_n_changes, 0);
  }

  void console_handles_arguments()
  {
    const MenuDialog menu;
    const Console console("q");
    QCOMPARE(menu.Execute({"dws"}), 0);
    for (const std::string arg: { "-h", "--help", "-v", "--version", "-p", "--play", "-d", "--demo" }) QCOMPARE(menu.Execute({"dws", arg}), 0);
    QCOMPARE(menu.Execute({"dws", "--nonsense"}), 1);
    QCOMPARE(menu.Execute({"dws", "-h", "-v"}), 1);
    QVERIFY(console.GetOutput().contains("Options:"));
    QVERIFY(console.GetOutput().contains(QString::fromStdString(menu.GetVersion()) + "\n"));
  }

  void other_keys_do_nothing()
  {
    QtDwsWidget game;
    game.show();
    QTest::keyClick(&game, Qt::Key_Space);
    QVERIFY(game.isVisible());
    QtMenuDialog menu;
    menu.ShowMenu();
    QTest::keyClick(&menu, Qt::Key_X);
    QVERIFY(menu.isVisible());
    QTest::keyClick(&menu, Qt::Key_Escape);
    QVERIFY(!menu.isVisible());
  }

  /// Tests R1.1: All requirements are kept in `docs/requirements.md`, in a table for each section
  void requirements_are_in_a_table_per_section()
  {
    QVERIFY(!read_requirements().isEmpty());
    const QStringList tables{find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)")};
    QCOMPARE(tables.size(), read_headings().size());
  }

  /// Tests R1.1.1: A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof'
  void requirements_tables_have_the_same_columns()
  {
    for (const QString& header: find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)"))
    {
      QCOMPARE(header, QString("| ID | Requirement | Status | Proof |"));
    }
  }

  /// Tests R1.1.2: The status of a requirement is 'Done' or 'To do'
  void requirements_have_a_valid_status()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.status == "To do", qPrintable(r.id));
    }
  }

  /// Tests R1.1.3: The proof is a test, a screenshot or a GitHub issue
  void requirements_have_valid_proof()
  {
    const QRegularExpression valid(
      R"(^(https://github\.com/richelbilderbeek/das_wahre_schlagerfest/(blob/main/das_wahre_schlagerfest_test\.cpp#L\d+|issues/\d+)|(screenshots/)?\w+\.png)$)"
    );
    for (const requirement& r: read_requirements())
    {
      const QStringList links{find_all(r.proof, R"(\[\d+\]\(([^)]*)\))")};
      QVERIFY2(!links.isEmpty(), qPrintable(r.id));
      for (const QString& link: links) QVERIFY2(valid.match(link).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.1.4: The pieces of proof are numbered, e.g. '1, 2, 3'
  void requirements_proof_is_numbered()
  {
    for (const requirement& r: read_requirements())
    {
      const QStringList numbers{find_all(r.proof, R"(\[([^\]]*)\])")};
      for (int i = 0; i != numbers.size(); ++i)
      {
        QVERIFY2(numbers[i] == QString::number(i + 1), qPrintable(r.id));
      }
    }
  }

  /// Tests R1.1.5: The proof for a requirement with the 'To do' status always links to a GitHub issue
  void requirements_to_do_have_an_issue()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.proof.contains("/issues/"), qPrintable(r.id));
    }
  }

  /// Tests R1.2: Each requirement has a number, `Ra.b` or `Ra.b.c`
  void requirements_have_a_number()
  {
    const QRegularExpression number(R"(^R\d+\.\d+(\.\d+)?$)");
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(number.match(r.id).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.2.1: Each requirement that is done, and can be tested by code, is tested by one test
  void requirements_are_tested_by_one_test()
  {
    const auto tests = find_requirement_tests();
    std::set<QString> ids;
    for (const requirement& r: read_requirements())
    {
      ids.insert(r.id);
      if (r.status != "Done") continue;
      const std::size_t n_tests{untestable_requirements.count(r.id) ? 0u : 1u};
      QVERIFY2(tests.count(r.id) == n_tests, qPrintable(r.id));
    }
    for (const auto& test: tests) QVERIFY2(ids.count(test.first) == 1, qPrintable(test.first));
  }

  /// Tests R1.3: The sections, requirements and their parts are numbered successively
  void requirements_are_numbered_successively()
  {
    int section{0};
    int place{0};
    int part{0};
    for (const QString& line: read("docs/requirements.md").split('\n'))
    {
      if (line.startsWith("## "))
      {
        ++section;
        place = 0;
        QVERIFY2(line.startsWith(QString("## %1. ").arg(section)), qPrintable(line));
      }
      const QStringList ids{find_all(line, R"(^\| (R\d\S*) \|)")};
      if (ids.isEmpty()) continue;
      const bool is_part{ids[0].count('.') == 2};
      part = is_part ? part + 1 : 0;
      if (!is_part) ++place;
      QString expected{QString("R%1.%2").arg(section).arg(place)};
      if (is_part) expected += QString(".%1").arg(part);
      QCOMPARE(ids[0], expected);
    }
  }

  /// Tests R1.4: When a requirement mentions another section, it links to that section
  void requirements_link_to_other_sections()
  {
    QStringList anchors;
    for (const QString& heading: read_headings())
    {
      anchors << heading.toLower().remove(QRegularExpression("[^a-z0-9 ]")).replace(' ', '-');
    }
    // The names of sections, with the number of that section
    const std::map<QString, QString> names{{"the screen", "R4."}, {"the website", "R8."}};
    for (const requirement& r: read_requirements())
    {
      for (const QString& anchor: find_all(r.text, R"(\]\(#([^)]*)\))"))
      {
        QVERIFY2(anchors.contains(anchor), qPrintable(r.id + ": " + anchor));
      }
      QString without_links{r.text.toLower()};
      without_links.remove(QRegularExpression(R"(\[[^\]]*\]\(#[^)]*\))"));
      for (const auto& name: names)
      {
        if (r.id.startsWith(name.second)) continue;
        QVERIFY2(!without_links.contains(name.first), qPrintable(r.id + ": " + name.first));
      }
    }
  }

  /// Tests R2.1: Das Wahre Schlagerfest is a Truly Fun Game with an Oktoberfest theme
  void game_has_an_oktoberfest_theme()
  {
    QVERIFY(read("docs/README.md").contains("Das Wahre Schlagerfest is a Truly Fun Game\nwith an Oktoberfest theme"));
  }

  /// Tests R2.2: The goal is to get three of the same tiles in a row, horizontally, vertically or diagonally, to remove these
  void three_in_a_row_are_removed()
  {
    const Tiles empty(5, std::vector<Tile>(5, e));
    // The first tile is a beer, that lands in the middle column
    const std::vector<Tiles> boards{
      { {e, e, e, e, e}, {e, e, e, e, e}, {e, e, e, e, e}, {e, e, e, e, e}, {b, b, e, e, e} },
      { {e, e, e, e, e}, {e, e, e, e, e}, {e, e, e, e, e}, {e, e, e, e, e}, {e, b, e, b, e} },
      { {e, e, e, e, e}, {e, e, e, e, e}, {e, e, e, e, e}, {e, e, b, e, e}, {e, e, b, e, e} }
    };
    for (const Tiles& board: boards)
    {
      TestDisplay display;
      Widget game(&display, 5, 5);
      game.SetTiles(board);
      while (game.GetCursor().y != 0 || display.m_n_changes == 0) press(game, Key::down);
      QVERIFY(game.GetTiles() == empty);
    }
    // Diagonally, to the left and to the right
    const std::vector<Tiles> diagonals{
      { {e, e, e, e, e}, {e, b, w, e, e}, {b, w, w, e, e} },
      { {e, e, e, e, e}, {e, e, w, b, e}, {e, e, w, w, b} }
    };
    for (const Tiles& board: diagonals)
    {
      TestDisplay display;
      Widget game(&display, 5, 3);
      game.SetTiles(board);
      press(game, Key::down);
      for (const std::vector<Tile>& row: game.GetTiles()) QCOMPARE(std::count(row.begin(), row.end(), b), 0);
    }
  }

  /// Tests R2.3: The game is played with the arrow keys
  void game_is_played_with_the_arrow_keys()
  {
    QtDwsWidget game;
    const Cursor& tile{game.GetGame().GetCursor()};
    QTest::keyClick(&game, Qt::Key_Left);
    QCOMPARE(tile.x, 3);
    QTest::keyClick(&game, Qt::Key_Right);
    QCOMPARE(tile.x, 4);
    QTest::keyClick(&game, Qt::Key_Down);
    QCOMPARE(tile.y, 1);
  }

  /// Tests R2.5: A tile only moves when the player moves it
  void tile_waits_for_the_player()
  {
    QtDwsWidget game;
    game.show();
    QTest::keyClick(&game, Qt::Key_Down);
    QTest::qWait(500);
    QCOMPARE(game.GetGame().GetCursor().x, 4);
    QCOMPARE(game.GetGame().GetCursor().y, 1);
  }

  /// Tests R2.6: The game can never be won. This is part of the joke
  void game_cannot_be_won()
  {
    // Removing all tiles does not end the game: there is just another tile
    TestDisplay display;
    Widget game(&display, 5, 2);
    game.SetTiles({ {e, e, e, e, e}, {b, b, e, e, e} });
    press(game, Key::down, 2);
    QVERIFY(game.GetTiles() == Tiles(2, std::vector<Tile>(5, e)));
    QVERIFY(!game.IsGameOver());
    QCOMPARE(game.GetCursor().y, 0);
    QVERIFY(game.GetCursor().tile != e);
    press(game, Key::down);
    QCOMPARE(game.GetCursor().y, 1);
  }

  /// Tests R2.7: The game describes itself as 'Truly Fun', in title case, which is defined
  void game_is_truly_fun()
  {
    for (const QString filename: { "docs/README.md", "docs/about.md", "docs/manual.md", "docs/devlog.md",
      "daswahreschlagerfestmenudialog.cpp", "debian/control", "debian/das_wahre_schlagerfest.6",
      "debian/das-wahre-schlagerfest.desktop" })
    {
      const QString text{read(filename)};
      QVERIFY2(text.count("truly fun", Qt::CaseInsensitive) == text.count("Truly Fun"), qPrintable(filename));
    }
    QVERIFY(QString::fromStdString(MenuDialog().GetAbout()).contains("a Truly Fun game"));
    QVERIFY(QString::fromStdString(MenuDialog().GetHelp()).contains("a Truly Fun game"));
    QVERIFY(read("docs/about.md").contains(
      "There is nothing that introduces stress/urgency\n> and whatever you do, you cannot die"
    ));
  }

  /// Tests R3.1: The game starts with an empty board of 9 x 5 squares and a beer at the top
  void game_starts_with_an_empty_board()
  {
    const QtDwsWidget game;
    QVERIFY(game.GetGame().GetTiles() == Tiles(5, std::vector<Tile>(9, e)));
    QCOMPARE(game.GetGame().GetCursor().x, 4);
    QCOMPARE(game.GetGame().GetCursor().y, 0);
    QVERIFY(game.GetGame().GetCursor().tile == b);
  }

  /// Tests R3.2: The left and right arrow keys move the tile, but not out of the board or through other tiles
  void tile_moves_sideways()
  {
    TestDisplay display;
    Widget game(&display);
    press(game, Key::left, 10);
    QCOMPARE(game.GetCursor().x, 0);
    press(game, Key::right, 20);
    QCOMPARE(game.GetCursor().x, 8);
    QCOMPARE(game.GetCursor().y, 0);
    Widget blocked(&display, 3, 3);
    blocked.SetTiles({ {e, e, e}, {b, e, w}, {b, e, w} });
    press(blocked, Key::down);
    press(blocked, Key::left);
    press(blocked, Key::right);
    QCOMPARE(blocked.GetCursor().x, 1);
    QCOMPARE(blocked.GetCursor().y, 1);
  }

  /// Tests R3.3: The down arrow key moves the tile down, until it stays there and a new tile appears at the top
  void tile_moves_down()
  {
    TestDisplay display;
    Widget game(&display);
    for (int y = 1; y != 5; ++y)
    {
      press(game, Key::down);
      QCOMPARE(game.GetCursor().y, y);
    }
    press(game, Key::down);
    QVERIFY(game.GetTiles()[4][4] == b);
    QCOMPARE(game.GetCursor().x, 4);
    QCOMPARE(game.GetCursor().y, 0);
    // The next tile lands on top of it
    press(game, Key::down, 4);
    QVERIFY(game.GetTiles()[3][4] != e);
  }

  /// Tests R3.4: Three in a row are removed, after which the tiles above these fall down. This can give another three in a row
  void tiles_fall_down()
  {
    TestDisplay display;
    Widget game(&display, 5, 4);
    game.SetTiles({ {e, e, e, e, e}, {e, e, e, w, e}, {e, e, w, b, e}, {e, e, w, w, b} });
    press(game, Key::down, 2);
    const Tiles expected{ {e, e, e, e, e}, {e, e, e, e, e}, {e, e, w, w, e}, {e, e, w, w, e} };
    QVERIFY(game.GetTiles() == expected);
    // When the beers are removed, the bratwursts get three in a row
    Widget again(&display, 5, 5);
    again.SetTiles({ {e, e, e, e, e}, {w, e, e, e, e}, {b, b, e, e, e}, {w, w, b, e, e}, {w, b, w, e, e} });
    press(again, Key::down, 3);
    const std::vector<Tile> row(5, e);
    const Tiles expected_again{ row, row, row, row, {e, b, b, e, e} };
    QVERIFY(again.GetTiles() == expected_again);
  }

  /// Tests R3.5: To prevent the game being won, a new tile is a beer if there are more than five beers, else a bratwurst if there are more than five bratwursts, else random
  void new_tile_depends_on_the_board()
  {
    const auto get_new_tile = [](const Tiles& tiles)
    {
      TestDisplay display;
      Widget game(&display, 7, 4);
      game.SetTiles(tiles);
      while (game.GetCursor().y != 0 || display.m_n_changes == 0) press(game, Key::down);
      return game.GetCursor().tile;
    };
    const std::vector<Tile> row(7, e);
    std::set<Tile> beers;
    std::set<Tile> bratwursts;
    std::set<Tile> few;
    std::srand(42);
    for (int i = 0; i != 100; ++i)
    {
      beers.insert(get_new_tile({ row, row, {b, b, w, e, w, b, b}, {w, w, b, e, w, w, b} }));
      bratwursts.insert(get_new_tile({ row, row, {e, e, w, e, w, e, w}, {w, w, b, e, w, w, b} }));
      few.insert(get_new_tile({ row, row, row, row }));
    }
    QVERIFY(beers == std::set<Tile>{b});
    QVERIFY(bratwursts == std::set<Tile>{w});
    QCOMPARE(few.size(), std::size_t(2));
  }

  /// Tests R3.6: The game is lost when the whole arena is filled with blocks, so that no new blocks can be added
  void game_ends_when_there_is_no_room()
  {
    TestDisplay display;
    Widget game(&display, 3, 3);
    game.SetTiles({ {e, e, e}, {b, e, w}, {w, w, b} });
    QVERIFY(!game.IsGameOver());
    press(game, Key::down, 2);
    QVERIFY(game.IsGameOver());
    // As long as there is room in one column, the game goes on
    Widget room(&display, 3, 3);
    room.SetTiles({ {e, e, e}, {e, e, w}, {w, w, b} });
    press(room, Key::down, 2);
    QVERIFY(!room.IsGameOver());
    QCOMPARE(room.GetCursor().x, 0);
  }

  /// Tests R3.7: Each game has different tiles
  void games_have_different_tiles()
  {
    std::set<std::string> games;
    for (unsigned int seed = 0; seed != 10; ++seed)
    {
      std::srand(seed);
      TestDisplay display;
      Widget game(&display);
      std::string tiles;
      for (int i = 0; i != 100; ++i)
      {
        tiles += ToChar(game.GetCursor().tile);
        press(game, Key::down);
      }
      games.insert(tiles);
    }
    QVERIFY(games.size() > 5);
    // The seed is the time
    for (const QString filename: { "main.cpp", "qtmain.cpp" }) QVERIFY(read(filename).contains("std::srand(static_cast<unsigned int>(std::time(nullptr)));"));
  }

  /// Tests R4.1: The game starts with a menu with the buttons 'Start', 'About' and 'Quit'
  void game_starts_with_a_menu()
  {
    QVERIFY(read("qtmain.cpp").contains("w.ShowMenu();"));
    QtMenuDialog menu;
    menu.ShowMenu();
    QCOMPARE(get_button(menu, "start").text(), "Start");
    QCOMPARE(get_button(menu, "about").text(), "About");
    QCOMPARE(get_button(menu, "quit").text(), "Quit");
    get_button(menu, "quit").click();
    QVERIFY(!menu.isVisible());
  }

  /// Tests R4.2: The squares show a beer, a bratwurst or the background image. The latter is an empty square
  void squares_show_tiles()
  {
    std::srand(42);
    QtDwsWidget game;
    QCOMPARE(get_inside(get_square(game, 4, 0)), get_inside(get_sprite("Beer")));
    std::set<Tile> shown;
    while (shown.size() != 3)
    {
      QTest::keyClick(&game, Qt::Key_Down);
      QVERIFY(!game.GetGame().IsGameOver());
      for (int y = 1; y != 5; ++y)
      {
        if (y == game.GetGame().GetCursor().y) continue;
        const Tile tile{game.GetGame().GetTiles()[y][4]};
        shown.insert(tile);
        const QImage sprite{get_sprite(tile == b ? "Beer" : (tile == w ? "Bratwurst" : "Smiley"))};
        QCOMPARE(get_inside(get_square(game, 4, y)), get_inside(sprite));
      }
    }
  }

  /// Tests R4.3: The board scales to the size of the window
  void board_scales()
  {
    QtDwsWidget game;
    QCOMPARE(game.sizeHint(), QSize(9 * 102, 5 * 102));
    game.GetGame().DoDisplay();
    // Black borders are at the sides that have too much room
    game.resize(459, 400);
    const QImage high{game.grab().toImage()};
    QCOMPARE(high.pixelColor(200, 10), QColor(Qt::black));
    QVERIFY(high.pixelColor(2, 200) != QColor(Qt::black));
    game.resize(1200, 255);
    const QImage wide{game.grab().toImage()};
    QCOMPARE(wide.pixelColor(10, 100), QColor(Qt::black));
    QVERIFY(wide.pixelColor(600, 2) != QColor(Qt::black));
  }

  /// Tests R4.4: The Escape key goes back to the menu
  void escape_goes_back_to_the_menu()
  {
    QtMenuDialog menu;
    menu.ShowMenu();
    get_button(menu, "start").click();
    QVERIFY(!menu.isVisible());
    QVERIFY(find_game());
    QTest::keyClick(find_game(), Qt::Key_Escape);
    QVERIFY(menu.isVisible());
    QVERIFY(!find_game());
  }

  /// Tests R4.5: When the arena is filled, a 'Game Won' screen invites the player to contact the author. After that, any key except the arrow keys goes back to the menu
  void game_shows_game_won()
  {
    // A small board, as the game is hard to lose on the normal one
    QtDwsWidget game(2, 2);
    QSignalSpy closed(&game, &QtDwsWidget::closed);
    game.show();
    for (int i = 0; i != 4; ++i) QTest::keyClick(&game, Qt::Key_Down);
    QVERIFY(game.GetGame().IsGameOver());
    // The invitation
    const QString invitation{QString::fromStdString(Widget::GetInvitation())};
    QVERIFY(invitation.contains("contact Richel Bilderbeek"));
    QVERIFY(invitation.contains("describe how you achieved this impossible feat"));
    QVERIFY(invitation.contains("https://github.com/richelbilderbeek/das_wahre_schlagerfest/issues"));
    QVERIFY(read("docs/manual.md").contains("https://github.com/richelbilderbeek/das_wahre_schlagerfest/issues"));
    // The yellow title, in the top half
    game.resize(game.sizeHint());
    const QImage image{game.grab().toImage()};
    int n_yellow{0};
    for (int x = 0; x != image.width(); ++x) n_yellow += image.pixelColor(x, image.height() / 4) == QColor(Qt::yellow);
    QVERIFY(n_yellow > 10);
    for (const Qt::Key key: { Qt::Key_Left, Qt::Key_Right, Qt::Key_Down }) QTest::keyClick(&game, key);
    QVERIFY(game.isVisible());
    // This signal shows the menu
    QTest::keyClick(&game, Qt::Key_Space);
    QVERIFY(!game.isVisible());
    QCOMPARE(closed.count(), 1);
  }

  /// Tests R4.6: 'About' shows the version of the game and its license
  void about_shows_the_version()
  {
    QtMenuDialog menu;
    menu.ShowMenu();
    get_button(menu, "about").click();
    const QString text{menu.findChild<QMessageBox *>()->text()};
    QVERIFY(text.contains("Version " + QString::fromStdString(MenuDialog().GetVersion())));
    QVERIFY(text.contains("GNU General Public License, version 3"));
  }

  /// Tests R4.7: The image of the beer is AI generated
  void beer_is_ai_generated()
  {
    // 'DasWahreSchlagerfestBeer.png' is made from this file
    QVERIFY(read("DasWahreSchlagerfestBeer.svg").contains("drawn by the AI Claude for Das Wahre Schlagerfest"));
    QCOMPARE(get_sprite("Beer").size(), QSize(102, 102));
  }

  /// Tests R4.8: The game can be controlled with a joystick too
  void game_can_be_controlled_with_a_joystick()
  {
    const Joystick rest{ReadJoystick()};
    const Joystick button{0.0, 0.0, true};
    const Joystick left{-100.0, 0.0, false};
    const Joystick right{100.0, 0.0, false};
    const Joystick up{0.0, -100.0, false};
    const Joystick down{0.0, 100.0, false};
    QVERIFY(!rest.is_button_pressed);
    QtMenuDialog menu;
    menu.ShowMenu();
    menu.activateWindow();
    QTRY_VERIFY(get_button(menu, "start").hasFocus());
    menu.OnJoystick(down);
    QVERIFY(get_button(menu, "about").hasFocus());
    menu.OnJoystick(up);
    QVERIFY(get_button(menu, "start").hasFocus());
    menu.OnJoystick(button);
    QVERIFY(!menu.isVisible());
    // The menu does not respond during the game
    menu.OnJoystick(rest);
    menu.OnJoystick(button);
    QtDwsWidget& game{*find_game()};
    // The button is still pressed
    game.OnJoystick(button);
    QVERIFY(game.isVisible());
    game.OnJoystick(rest);
    const Cursor& tile{game.GetGame().GetCursor()};
    game.OnJoystick(left);
    QCOMPARE(tile.x, 3);
    game.OnJoystick(right);
    QCOMPARE(tile.x, 4);
    game.OnJoystick(down);
    QCOMPARE(tile.y, 1);
    game.OnJoystick(button);
    QVERIFY(menu.isVisible());
    // The button is still pressed: this does not start another game
    menu.OnJoystick(button);
    QVERIFY(menu.isVisible());
    // Pressing the button without a selected button does nothing
    menu.OnJoystick(rest);
    menu.setFocus();
    menu.OnJoystick(button);
    QVERIFY(menu.isVisible());
    // The joystick is checked by timers
    QTest::qWait(300);
    QVERIFY(menu.isVisible());
  }

  /// Tests R4.9: The console version shows the game in the terminal, in which a human or the computer can play
  void console_shows_the_game()
  {
    {
      // Unknown keys are ignored
      const Console console("xadsssssq");
      QCOMPARE(MenuDialog().Execute({"dws", "--play"}), 0);
      const QStringList boards{console.GetOutput().split("\n\n")};
      QVERIFY(boards[0].startsWith("....V....\n........."));
      QVERIFY(boards[1].startsWith("...V.....\n........."));
      QVERIFY(boards[2].startsWith("....V....\n........."));
      QVERIFY(boards[7].endsWith("....V...."));
      QVERIFY(!console.GetOutput().contains("Game Won"));
    }
    {
      const Console console;
      QCOMPARE(MenuDialog().Execute({"dws", "--demo"}), 0);
      // The board at the start and after each of the 100 moves
      QCOMPARE(console.GetOutput().count("\n\n"), 101);
    }
  }

  /// Tests R4.10: The bratwurst is an AI generated image, in the same style as the beer. It is only a bratwurst and does not contain a bread bun, nor sauce
  void bratwurst_is_ai_generated_in_the_style_of_the_beer()
  {
    // 'DasWahreSchlagerfestBratwurst.png' is made from this file
    const QString bratwurst{read("DasWahreSchlagerfestBratwurst.svg")};
    QVERIFY(bratwurst.contains("drawn by the AI Claude for Das Wahre Schlagerfest"));
    QVERIFY(bratwurst.contains("in the same style as the beer"));
    QVERIFY(bratwurst.contains("bratwurst, on its own"));
    QVERIFY(!bratwurst.contains("bun"));
    QVERIFY(!bratwurst.contains("mustard"));
    QVERIFY(!bratwurst.contains("ketchup"));
    QVERIFY(!bratwurst.contains("sauce"));
    QCOMPARE(get_sprite("Bratwurst").size(), get_sprite("Beer").size());
  }

  /// Tests R4.11: The background image is an AI generated image, in the same style as the beer and bratwurst. In subtle greytones only, it shows a stereotypical beautiful, young adult woman smiling
  void background_image_is_ai_generated_in_greytones()
  {
    // 'DasWahreSchlagerfestSmiley.png' is made from this file
    const QString background{read("DasWahreSchlagerfestSmiley.svg")};
    QVERIFY(background.contains("drawn by the AI Claude for Das Wahre Schlagerfest"));
    QVERIFY(background.contains("in the same style as the beer and bratwurst"));
    QVERIFY(background.contains("young adult woman, smiling"));
    const QImage image{get_sprite("Smiley")};
    QCOMPARE(image.size(), get_sprite("Beer").size());
    for (int y = 0; y != image.height(); ++y)
    {
      for (int x = 0; x != image.width(); ++x)
      {
        const QColor c{image.pixelColor(x, y)};
        // Greytones only
        QCOMPARE(c.red(), c.green());
        QCOMPARE(c.green(), c.blue());
        // Subtle: neither near black, nor near white
        QVERIFY(c.red() >= 0x80);
        QVERIFY(c.red() <= 0xF0);
      }
    }
  }

  /// Tests R4.12: The beer and the bratwurst have a black, rectangular border, to indicate that these are blocks in a block game
  void blocks_have_a_black_border()
  {
    std::srand(42);
    QtDwsWidget game;
    // Count the black pixels in the border of a square
    const auto count_black = [&game](const int y)
    {
      const QImage square{get_square(game, 4, y)};
      const QRect inside{square.rect().adjusted(border_width, border_width, -border_width, -border_width)};
      int n_black{0};
      for (int i = 0; i != square.width() * square.height(); ++i)
      {
        const QPoint pixel(i % square.width(), i / square.width());
        n_black += !inside.contains(pixel) && square.pixelColor(pixel) == QColor(Qt::black);
      }
      return n_black;
    };
    const int n_border{(102 * 102) - ((102 - (2 * border_width)) * (102 - (2 * border_width)))};
    // The tile that the player moves
    QCOMPARE(count_black(0), n_border);
    // The tiles on the board. An empty square is not a block, hence has no border
    std::set<Tile> shown;
    while (shown.size() != 3)
    {
      QTest::keyClick(&game, Qt::Key_Down);
      QVERIFY(!game.GetGame().IsGameOver());
      for (int y = 1; y != 5; ++y)
      {
        if (y == game.GetGame().GetCursor().y) continue;
        const Tile tile{game.GetGame().GetTiles()[y][4]};
        shown.insert(tile);
        QCOMPARE(count_black(y), tile == e ? 0 : n_border);
      }
    }
  }

  /// Tests R5.1: The code is at <https://github.com/richelbilderbeek/das_wahre_schlagerfest>
  void code_is_on_github()
  {
    QVERIFY(read("zensical.toml").contains("repo_url = \"https://github.com/richelbilderbeek/das_wahre_schlagerfest\""));
  }

  /// Tests R5.2: Written in C++17
  void code_is_cpp17()
  {
    QCOMPARE(__cplusplus / 100, 2017L);
  }

  /// Tests R5.3: The game uses Qt 6
  void game_uses_qt6()
  {
    QCOMPARE(QT_VERSION_MAJOR, 6);
    QVERIFY(read("das_wahre_schlagerfest.pro").contains("lessThan(QT_MAJOR_VERSION, 6): error"));
  }

  /// Tests R5.4: The game is free software, with the GPL 3.0 license
  void license_is_gpl3()
  {
    QVERIFY(read("LICENSE").contains("GNU GENERAL PUBLIC LICENSE"));
    QVERIFY(read("LICENSE").contains("Version 3"));
  }

  /// Tests R5.5: Das Wahre Schlagerfest has a 100% code coverage
  void code_coverage_is_complete()
  {
    // No line of the code is excluded from being measured
    QDir folder{QDir::current()};
    while (!folder.exists("docs/requirements.md")) QVERIFY(folder.cdUp());
    for (const QString& filename: folder.entryList({"*.cpp", "*.h"}))
    {
      if (filename.endsWith("_test.cpp")) continue;
      QVERIFY2(!read(filename).contains("_EXCL_"), qPrintable(filename));
      QVERIFY2(!read(".github/workflows/check_build.yaml").contains(filename), qPrintable(filename));
    }
    const QString script{read(".github/workflows/check_build.yaml")};
    for (const QString text: { "--fail-under-line 100", "--fail-under-branch 100", "start_and_close_game.sh" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R5.6: The proof of a requirement that is tested by code is a direct link to its test
  void requirements_link_to_their_test()
  {
    const auto tests = find_requirement_tests();
    for (const requirement& r: read_requirements())
    {
      if (r.status != "Done" || untestable_requirements.count(r.id)) continue;
      const auto test = tests.find(r.id);
      QVERIFY2(test != tests.end(), qPrintable(r.id));
      // If this fails, run 'scripts/update_requirements_proof.py'
      QVERIFY2(r.proof.contains("/blob/main/" + test->second + ")"), qPrintable(r.id));
    }
  }

  /// Tests R6.1: The game is cross-platform: it runs on Linux and Windows
  void game_runs_on_linux_and_windows()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_desktop:"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_windows:"));
  }

  /// Tests R6.2: The Windows version can be downloaded and runs without installing Qt
  void windows_version_is_self_contained()
  {
    QVERIFY(read("docs/README.md").contains("das_wahre_schlagerfest_windows.zip"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("keep running without Qt being installed"));
  }

  /// Tests R6.3: The game can be played in a web browser
  void game_can_be_played_in_a_browser()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_wasm:"));
    QVERIFY(read("docs/play.md").contains("<iframe src=\"game/das_wahre_schlagerfest.html\""));
  }

  /// Tests R6.4: The game can be played on itch.io
  void game_is_on_itch()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.itch.io/das-wahre-schlagerfest"));
  }

  /// Tests R6.5: Every change to the game is uploaded to itch.io automatically
  void game_is_uploaded_to_itch()
  {
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("workflow_run:"));
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("butler push"));
  }

  /// Tests R6.6: The game can be downloaded as a Debian package
  void game_is_a_debian_package()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.github.io/das_wahre_schlagerfest/das_wahre_schlagerfest.deb"));
    QVERIFY(read("debian/control").contains("Package: das-wahre-schlagerfest"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("name: das_wahre_schlagerfest_debian"));
  }

  /// Tests R6.7: A new GitHub release is created upon each release, with the Windows version and the Debian package
  void each_release_is_a_github_release()
  {
    const QString workflow{read(".github/workflows/release_github.yaml")};
    QVERIFY(workflow.contains("workflow_run:"));
    // The version of a release is the version of the game
    QVERIFY(workflow.contains("daswahreschlagerfestmenudialog.cpp"));
    QVERIFY(read("daswahreschlagerfestmenudialog.cpp").contains("return \"" + QString::fromStdString(MenuDialog().GetVersion()) + "\";"));
    QVERIFY(workflow.contains("gh release create \"v$VERSION\""));
    QVERIFY(workflow.contains("das_wahre_schlagerfest_windows.zip"));
    QVERIFY(workflow.contains("das_wahre_schlagerfest.deb"));
  }

  /// Tests R7.1: A CI script checks that the game builds and that its tests pass
  void ci_builds_and_tests()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("qmake6 das_wahre_schlagerfest.pro"));
    QVERIFY(read(".github/workflows/check_build.yaml").contains("./das_wahre_schlagerfest_test"));
  }

  /// Tests R7.2: A CI script checks that the code coverage is 100%
  void ci_checks_coverage()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("Measure code coverage, fail if below 100%"));
  }

  /// Tests R7.3: A CI script checks that the desktop versions start and keep running
  void ci_starts_the_desktop_versions()
  {
    QCOMPARE(read(".github/workflows/build_game.yaml").count("The game must start and keep running"), 2);
  }

  /// Tests R7.4: A CI script checks that the browser version works, by playing it in a browser
  void ci_plays_the_browser_version()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("python scripts/test_play_page.py"));
  }

  /// Tests R7.5: A CI script checks the style of all Markdown files
  void ci_checks_markdown()
  {
    QVERIFY(read(".github/workflows/check_markdown.yaml").contains("markdownlint"));
  }

  /// Tests R7.6: A CI script checks the spelling of all Markdown files
  void ci_checks_spelling()
  {
    QVERIFY(read(".github/workflows/check_spelling.yaml").contains("pyspelling"));
  }

  /// Tests R7.7: A CI script checks for broken links
  void ci_checks_links()
  {
    QVERIFY(read(".github/workflows/check_links.yaml").contains("link-check"));
  }

  /// Tests R7.8: A CI script checks that the Debian package installs, runs and uninstalls
  void ci_checks_the_debian_package()
  {
    const QString script{read(".github/workflows/build_game.yaml")};
    for (const QString text: { "\"debian:13\"", "\"ubuntu:24.04\"", "The package must install",
      "The installed game must run on a screen", "The package must uninstall" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R7.9: The game's code coverage is displayed as a badge in the root `README.md` file
  void readme_shows_code_coverage_badge()
  {
    const QString readme{read("README.md")};
    QVERIFY(readme.contains("codecov.io/gh/richelbilderbeek/"));
    QVERIFY(readme.contains("badge.svg"));
  }

  /// Tests R8.1: There is a Zensical website about the game, that is updated by a CI script
  void website_is_updated_by_ci()
  {
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("zensical build"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("actions/deploy-pages"));
  }

  /// Tests R8.2: The 'Play' page has the game, playable in the browser
  void play_page_has_the_game()
  {
    QVERIFY(read("zensical.toml").contains("\"play.md\""));
    QVERIFY(read("docs/play.md").contains("<iframe"));
  }

  /// Tests R8.3: The 'Devlog' page has the posts of the devlog on itch.io, newest first
  void devlog_is_newest_first()
  {
    const QStringList dates{find_all(read("docs/devlog.md"), R"(^(\d{4}-\d{2}-\d{2})\. )")};
    QVERIFY(!dates.isEmpty());
    QVERIFY(std::is_sorted(dates.rbegin(), dates.rend()));
  }

  /// Tests R8.4: The visitors of each page are counted with GoatCounter, without using cookies
  void visitors_are_counted()
  {
    QVERIFY(read("zensical.toml").contains("javascripts/goatcounter.js"));
    QVERIFY(read("docs/javascripts/goatcounter.js").contains("goatcounter.com"));
  }

  /// Tests R8.5: The 'Screenshots' page shows screenshots of new features in later releases
  void screenshots_page_shows_new_features()
  {
    QVERIFY(read("zensical.toml").contains("{ \"Screenshots\" = \"screenshots.md\" }"));
    const QString page{read("docs/screenshots.md")};
    const QStringList versions{find_all(page, R"(^## (Next version|Version \d+\.\d+)$)")};
    QVERIFY(versions.size() > 1);
    // Each version says what is new and shows it
    for (const QString& section: page.split("\n## ").mid(1))
    {
      QVERIFY2(section.contains("\nNew: "), qPrintable(section));
      const QStringList pictures{find_all(section, R"(!\[[^\]]+\]\(([^)]+)\))")};
      QVERIFY2(!pictures.isEmpty(), qPrintable(section));
      for (const QString& picture: pictures) QVERIFY(!read_bytes("docs/" + picture).isEmpty());
    }
  }

  /// Tests R8.6: The website matches the theme of the game and uses in-game sprites
  void website_uses_in_game_sprites()
  {
    QVERIFY(read("zensical.toml").contains("\"stylesheets/das_wahre_schlagerfest.css\""));
    const QString style{read("docs/stylesheets/das_wahre_schlagerfest.css")};
    // The gradient and the colors of the menu
    for (const QString color: { "#ff6500", "#ffc500" })
    {
      QVERIFY2(read("qtdaswahreschlagerfestmenudialog.ui").contains(color), qPrintable(color));
      QVERIFY2(style.contains(color), qPrintable(color));
    }
    for (const QString name: { "Beer", "Bratwurst", "Smiley" })
    {
      const QString sprite{"DasWahreSchlagerfest" + name + ".png"};
      QVERIFY2(read("DasWahreSchlagerfest.qrc").contains(sprite), qPrintable(sprite));
      QVERIFY2(style.contains("../" + sprite), qPrintable(sprite));
      QVERIFY2(read_bytes("docs/" + sprite) == read_bytes(sprite), qPrintable(sprite));
    }
  }

  /// Tests R8.7: Upon each release, a devlog post is published on itch.io and shown on the 'Devlog' page
  void each_release_has_a_devlog_post()
  {
    // The newest post is about the current version, and links to that post on itch.io
    const QString devlog{read("docs/devlog.md")};
    const QString version{QString::fromStdString(MenuDialog().GetVersion())};
    const QString heading{"## Version " + version + ":"};
    QVERIFY2(devlog.contains(heading), qPrintable(heading));
    QCOMPARE(devlog.indexOf("## "), devlog.indexOf(heading));
    const QString after{devlog.mid(devlog.indexOf(heading))};
    QVERIFY(after.contains("[This post on itch.io](https://richelbilderbeek.itch.io/das-wahre-schlagerfest/devlog/"));
  }
};

QTEST_MAIN(das_wahre_schlagerfest_test)
#include "das_wahre_schlagerfest_test.moc"
