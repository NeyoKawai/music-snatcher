#include "menu.hpp"
#include <clocale>
#include <ncurses.h>
#include <string>
#include <vector>

struct MenuItem {
  std::string title;
  MenuAction action;
};

Menu::Menu() {}

void Menu::draw() {
  clear();

  int height, width;
  getmaxyx(stdscr, height, width);
  if (width < 80 || height < 24) {
    mvprintw(0, 0, "Terminal too small (min 80x24)");
    refresh();
    return;
  }
  std::string title = "MUSIC SNATCH";
  int title_x = (width - (int)title.size()) / 2;
  attron(A_BOLD);
  mvprintw(1, title_x, "~ %s ~", title.c_str());
  attroff(A_BOLD);

  mvhline(2, 2, ACS_HLINE, width - 4);
  mvprintw(2, 2, "♪");
  mvprintw(2, width - 3, "♪");

  std::vector<MenuItem> items = {{"Start", MenuAction::Start},
                                 {"Settings", MenuAction::Settings},
                                 {"Exit", MenuAction::Exit}};

  const int menu_w = 22;
  const int menu_h = (int)items.size() * 2 + 2;
  const int menu_x = 4;
  const int menu_y = height / 2 - menu_h / 2;

  mvaddch(menu_y, menu_x, ACS_ULCORNER);
  mvaddch(menu_y, menu_x + menu_w - 1, ACS_URCORNER);
  mvaddch(menu_y + menu_h - 1, menu_x, ACS_LLCORNER);
  mvaddch(menu_y + menu_h - 1, menu_x + menu_w - 1, ACS_LRCORNER);

  for (int i = 1; i < menu_x - 1; i++) {
    mvaddch(menu_y, menu_x + i, ACS_HLINE);
    mvaddch(menu_y + menu_h - 1, menu_x + i, ACS_HLINE);
  }
  for (int i = 1; i < menu_h - 1; i++) {
    mvaddch(menu_y + i, menu_x, ACS_VLINE);
    mvaddch(menu_y + i, menu_x + menu_w - 1, ACS_VLINE);
  }

  for (size_t i = 0; i < items.size(); i++) {
    int item_y = menu_y + 1 + (int)i * 2;
    if ((int)i == selected) {
      attron(A_REVERSE | A_BOLD);
      mvprintw(item_y, menu_x + 1, " > %-16s ", items[i].title.c_str());
      attroff(A_REVERSE | A_BOLD);
    } else {
      mvprintw(item_y, menu_x + 1, "   %-16s ", items[i].title.c_str());
    }
  }

  int art_x = width / 2 + 6;
  int art_y = height / 2 - 6;
  const char *vinyl[] = {
      "        .--------.        ",   "      .'          '.      ",
      "     /   .------.   \\     ",  "    /   /        \\   \\    ",
      "   |   |    o     |   |   ",   "   |   |          |   |   ",
      "    \\   \\        /   /    ", "     \\   '------'   /     ",
      "      '.          .'      ",   "        '--------'        ",
  };
  for (int i = 0; i < 10; i++) {
    mvprintw(art_y + i, art_x, "%s", vinyl[i]);
  }

  mvprintw(art_y - 1, art_x + 2, "♪");
  mvprintw(art_y + 1, art_x + 27, "♫");
  mvprintw(art_y + 8, art_x - 2, "♫");

  // Footer
  mvhline(height - 3, 2, ACS_HLINE, width - 4);
  mvprintw(height - 3, 2, "┤");
  mvprintw(height - 3, width - 3, "├");
  mvprintw(height - 2, 2, " ↑↓: Navigate  │  ENTER: Select  │  Q: Quit ");
  refresh();
}

MenuAction Menu::run() {
  int ch;

  while (true) {
    draw();
    ch = getch();

    switch (ch) {
    case KEY_UP:
      selected = (selected + 2) % 3;
      break;

    case KEY_DOWN:
      selected = (selected + 1) % 3;
      break;

    case '\n':
    case KEY_ENTER:
      switch (selected) {
      case 0:
        return MenuAction::Start;
      case 1:
        return MenuAction::Settings;
      case 2:
        return MenuAction::Exit;
      }
      break;
    case 'q':
    case 'Q':
      return MenuAction::Exit;
    }
  }
}
MenuAction greeter_screen() {
  setlocale(LC_ALL, "");
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);

  Menu menu;
  MenuAction action = menu.run();
  endwin();
  return action;
}
