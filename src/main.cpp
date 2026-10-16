#include <iostream>
#include <vector>
/* SRC FILES */
#include "downloader.h"
int main(void) {
  std::string home = std::getenv("HOME");
  std::string out_dir = home + "/Snatched Music/";
  if (!can_resolve("www.youtube.com")) {
    std::cerr << "DNS can't resolve youtube.com, check your VPN/DNS.\n";
    return 2;
  }
  std::vector<std::string> queries = read_lines("music_list.txt");
  int failed = 0;

  for (const auto &q : queries) {
    std::cout << "==> " << q << '\n';
    if (download("ytsearch1:" + q, out_dir) != 0) {
      std::cerr << "can't be downloaded: " << q << '\n';
      ++failed;
    }
  }
  return failed == 0 ? 0 : 1;
}
