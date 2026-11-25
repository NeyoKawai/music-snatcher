
#include "menu.hpp"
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

  // Header
  mvprintw(1, 2, "Music Snatch");
  mvhline(2, 2, ACS_HLINE, width - 4);

  // Menu
  int menu_x = 4;
  int menu_y = height / 2 - 2;

  std::vector<MenuItem> items = {{"Start", MenuAction::Start},
                                 {"Settings", MenuAction::Settings},
                                 {"Exit", MenuAction::Exit}};

  for (int i = 0; i < items.size(); i++) {
    if (i == selected) {
      attron(A_REVERSE | A_BOLD);
      mvprintw(menu_y + i, menu_x, " > %s ", items[i].title.c_str());
      attroff(A_REVERSE | A_BOLD);
    } else {
      mvprintw(menu_y + i, menu_x, "   %s", items[i].title.c_str());
    }
  }

  // ASCII art
  int art_x = width / 2 + 5;
  int art_y = height / 2 - 3;

  mvprintw(art_y, art_x, " /\\_/\\\\");
  mvprintw(art_y + 1, art_x, "( o.o )");
  mvprintw(art_y + 2, art_x, " > ^ <");

  mvprintw(art_y + 4, art_x, "N E Y O");
  mvprintw(art_y + 5, art_x, "SYSTEM");

  // Footer
  mvhline(height - 3, 2, ACS_HLINE, width - 4);
  mvprintw(height - 2, 2, "UP/DOWN: Navigate | ENTER: Select | Q: Exit");

  refresh();
}

MenuAction Menu::run() {
  // Постоянный список пунктов пока находится в draw().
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
      return static_cast<MenuAction>(selected);

    case 'q':
    case 'Q':
      return MenuAction::Exit;
    }
  }
}
void greeter_screen() {
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);

  Menu menu;
  MenuAction action = menu.run();
  endwin();
  switch (action) {
  case MenuAction::Start:
    // START
    break;
  case MenuAction::Settings:
    // SETTINGS
    break;
  case MenuAction::Exit:
    exit(0);
  }
}
