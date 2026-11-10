#include "config.h"
#include "downloader.h"
#include <iostream>

DownloadOptions configure() {
  DownloadOptions options;

  int choice;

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
  std::cout << "\n\n\n";
  std::cout << "Select Your Browser\n";
  std::cout << "1. Firefox\n";
  std::cout << "2. Chrome\n";
  std::cout << "3. Brave\n";
  std::cout << "4. TorBrowser\n";
  std::cout << "5. Opera\n";
  std::cin >> choice;
  switch (choice) {
  case 1:
    options.cookies_browser = "firefox";
  default:
    options.cookies_browser = "firefox";
  }
  return options;
}
