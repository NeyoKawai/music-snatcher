#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <ncurses.h>
#include <string>
#include <vector>

#include "config.h"
#include "downloader.h"
#include "menu.hpp"

namespace fs = std::filesystem;

int main(int argc, char **argv) {
  DownloadOptions opts;
  switch (greeter_screen()) {
  case MenuAction::Start:
    // snatching_screen(); // Пока что заглушка
    break;
  case MenuAction::Settings: {
    DownloadOptions opts = configure();
    break;
  }
  case MenuAction::Exit:
    return 0;
  }
  std::cout << "Output directory: " << fs::absolute(opts.out_dir) << '\n';
  // opts.out_dir = fs::path(home ? home : ".") / "Snatched Music";
  const fs::path list_path = argc > 1 ? argv[1] : "music_list.txt";

  std::error_code ec;
  fs::create_directories(opts.out_dir, ec);
  if (ec) {
    std::cerr << "can't create " << opts.out_dir << ": " << ec.message()
              << '\n';
    return 2;
  }

  if (!can_resolve("www.youtube.com")) {
    std::cerr << "warning: DNS can't resolve youtube.com, check VPN/DNS\n";
  }
  std::vector<std::string> queries;
  try {
    queries = read_lines(list_path);
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return 2;
  }

  std::size_t failed = 0;
  for (const auto &q : queries) {
    std::cout << "==> " << q << '\n';
    try {
      if (download(q, opts) != 0) {
        std::cerr << "can't be downloaded: " << q << '\n';
        ++failed;
      }
    } catch (const std::exception &e) {
      std::cerr << e.what() << '\n';
      return 2;
    }
  }

  const std::size_t total = queries.size();
  std::cout << "\n====================================\n"
            << "Download finished!\n"
            << "Total: " << total << '\n'
            << "Success: " << total - failed << '\n';
  if (failed > 0)
    std::cout << "Failed: " << failed << '\n';
  std::cout << "====================================\n";
  return failed == 0 ? 0 : 1;
}
