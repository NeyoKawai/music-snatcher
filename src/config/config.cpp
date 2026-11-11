#include "config.h"
#include "downloader.h"
#include <iostream>

DownloadOptions configure() {
  DownloadOptions options;

  int choice;
  std::cout << "\033[2J\033[1;1H";
  std::cout << "###########################################\n";
  std::cout << "# Welcome to Music Snatcher configuartion!#\n";
  std::cout << "##########################################\n";

  std::cout << "Select Your Download Source\n";
  std::cout << "1. Youtube\n";
  std::cout << "2. SoundCloud\n";
  std::cout << "3. Youtube Music\n";

  std::cin >> choice;

  switch (choice) {
  case 1:
    options.search_prefix = "ytsearch1:";
    break;
  case 2:
    options.search_prefix = "scsearch1:";
    break;
  case 3:
    options.search_prefix = "ytmsearch1:";
    break;
  default:
    std::cout << "Invalid choice!\n";
    break;
  }
  std::cout << "\033[2J\033[1;1H";
  std::cout << "Select Your Browser\n";
  std::cout << "1. Firefox\n";
  std::cout << "2. Chrome\n";
  std::cout << "3. Brave\n";
  std::cout << "4. Opera\n";
  std::cout << "5. Chromium\n";
  std::cout << "6. Edge\n";
  std::cout << "7. Vivaldi\n";

  std::cin >> choice;

  switch (choice) {
  case 1:
    options.cookies_browser = "firefox";
    break;
  case 2:
    options.cookies_browser = "chrome";
    break;
  case 3:
    options.cookies_browser = "brave";
    break;
  case 4:
    options.cookies_browser = "opera";
    break;
  case 5:
    options.cookies_browser = "chromium";
    break;
  case 6:
    options.cookies_browser = "edge";
    break;
  case 7:
    options.cookies_browser = "vivaldi";
    break;
  default:
    std::cerr << "Invalid browser selection\n";
    break;
  }
  std::string path;
  std::cout << "\033[2J\033[1;1H";
  std::cout << "Now set your PATH!\n";
  std::getline(std::cin >> std::ws, path);
  options.out_dir = path;
  std::cout << "\033[2J\033[1;1H";
  return options;
}
