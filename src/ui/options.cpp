#include "options.h"

#include <ncurses.h>
#include <string>
#include <vector>

// ─── Переиспользуемые виджеты ──────────────────────────────────

namespace {

struct Frame {
  std::string title;
  std::string footer;
};

void draw_frame(const Frame &f) {
  int h, w;
  getmaxyx(stdscr, h, w);

  attron(A_REVERSE | A_BOLD);
  mvhline(0, 0, ' ', w);
  mvprintw(0, 2, " MUSIC SNATCH  ·  %s", f.title.c_str());
  attroff(A_REVERSE | A_BOLD);

  attron(A_REVERSE);
  mvhline(h - 1, 0, ' ', w);
  mvprintw(h - 1, 2, " %s", f.footer.c_str());
  attroff(A_REVERSE);
}

// Возвращает индекс или -1 при ESC.
int select_from_list(int y, int x, int width,
                     const std::vector<std::string> &items, int initial = 0) {
  int sel = initial;
  int h, w;
  getmaxyx(stdscr, h, w);
  (void)h;
  (void)w;

  while (true) {
    for (size_t i = 0; i < items.size(); i++) {
      bool active = ((int)i == sel);
      if (active)
        attron(A_REVERSE | A_BOLD);
      mvprintw(y + (int)i, x, " %c %-*s ", active ? '>' : ' ', width - 4,
               items[i].c_str());
      if (active)
        attroff(A_REVERSE | A_BOLD);
    }
    refresh();

    int ch = getch();
    if (ch == KEY_UP)
      sel = (sel + (int)items.size() - 1) % (int)items.size();
    else if (ch == KEY_DOWN)
      sel = (sel + 1) % (int)items.size();
    else if (ch == '\n' || ch == KEY_ENTER)
      return sel;
    else if (ch == 27)
      return -1;
  }
}

// Ввод строки с предзаполненным текстом. ESC — отмена (возвращает initial).
std::string input_line(int y, int x, int width, const std::string &initial) {
  echo();
  curs_set(1);

  std::string buf = initial;
  int cx = x; // позиция курсора в экранных координатах

  auto redraw = [&]() {
    mvhline(y, x, ' ', width);
    mvprintw(y, x, "%.*s", width, buf.c_str());
    move(y, cx);
    refresh();
  };
  redraw();

  while (true) {
    int ch = getch();
    if (ch == '\n' || ch == KEY_ENTER)
      break;
    if (ch == 27) {
      buf = initial;
      break;
    } // ESC — вернуть дефолт
    if ((ch == KEY_BACKSPACE || ch == 127) && cx > x) {
      buf.erase(cx - x - 1, 1);
      cx--;
    } else if (ch >= 32 && ch < 127 && cx < x + width) {
      buf.insert(cx - x, 1, (char)ch);
      cx++;
    }
    redraw();
  }

  noecho();
  curs_set(0);
  return buf;
}

// Индикатор шага: ●○○
std::string step_dots(int current, int total) {
  std::string s;
  for (int i = 0; i < total; i++)
    s += (i == current) ? "\u25CF" : "\u25CB"; // ● ○
  return s;
}

} // namespace

// ─── Сам визард ─────────────────────────────────────────────────

DownloadOptions configure() {
  DownloadOptions options = load_options(default_config_path());
  const int total_steps = 3;
  const int list_x = 4;
  const int list_w = 32;

  // ── Шаг 1: источник ──
  {
    clear();
    draw_frame({"Settings · Step 1/3",
                "↑↓: Navigate  │  ENTER: Next  │  ESC: Cancel"});
    mvprintw(2, list_x, "Download source");
    mvhline(3, list_x, ACS_HLINE, list_w);

    std::vector<std::string> sources = {"YouTube", "SoundCloud",
                                        "YouTube Music"};
    int idx = select_from_list(5, list_x, list_w, sources, 0);
    if (idx < 0)
      return options;

    static const char *prefixes[] = {"ytsearch1:", "scsearch1:", "ytmsearch1:"};
    options.search_prefix = prefixes[idx];

    mvprintw(5 + (int)sources.size() + 1, list_x, "%s",
             step_dots(0, total_steps).c_str());
  }

  // ── Шаг 2: браузер ──
  {
    clear();
    draw_frame({"Settings · Step 2/3",
                "↑↓: Navigate  │  ENTER: Next  │  ESC: Cancel"});
    mvprintw(2, list_x, "Cookies from browser");
    mvhline(3, list_x, ACS_HLINE, list_w);

    std::vector<std::string> browsers = {
        "Firefox", "Chrome", "Brave", "Opera", "Chromium", "Edge", "Vivaldi"};
    int idx = select_from_list(5, list_x, list_w, browsers, 0);
    if (idx < 0)
      return options;

    static const char *names[] = {"firefox",  "chrome", "brave",  "opera",
                                  "chromium", "edge",   "vivaldi"};
    options.cookies_browser = names[idx];

    mvprintw(5 + (int)browsers.size() + 1, list_x, "%s",
             step_dots(1, total_steps).c_str());
  }

  // ── Шаг 3: путь ──
  {
    clear();
    draw_frame({"Settings · Step 3/3", "ENTER: Confirm  │  ESC: Cancel"});
    mvprintw(2, list_x, "Output directory");
    mvhline(3, list_x, ACS_HLINE, list_w + 30);

    mvprintw(5, list_x, "Path: ");
    std::string path = input_line(5, list_x + 6, 60, options.out_dir.string());
    if (!path.empty())
      options.out_dir = path;

    // Проверим существование — предложим создать.
    if (!std::filesystem::exists(options.out_dir)) {
      mvprintw(7, list_x, "Directory doesn't exist. Create? [y/n]");
      int ch = getch();
      if (ch == 'y' || ch == 'Y') {
        std::error_code ec;
        std::filesystem::create_directories(options.out_dir, ec);
        if (ec) {
          mvprintw(8, list_x, "Failed: %s", ec.message().c_str());
          mvprintw(9, list_x, "Press any key...");
          getch();
        }
      }
    }

    mvprintw(11, list_x, "%s", step_dots(2, total_steps).c_str());
  }
  save_options(options, default_config_path());
  clear();
  return options;
}
