#include "config.h"
#include <cstdlib>
#include <fstream>

std::filesystem::path default_music_dir() {
  if (const char *xdg = std::getenv("XDG_MUSIC_DIR"); xdg && *xdg)
    return xdg;
  if (const char *home = std::getenv("HOME"); home && *home)
    return std::filesystem::path(home) / "Music";
  return std::filesystem::current_path() / "Music";
}

std::filesystem::path default_config_path() {
  if (const char *xdg = std::getenv("XDG_CONFIG_HOME"); xdg && *xdg)
    return std::filesystem::path(xdg) / "music-snatch" / "config";
  if (const char *home = std::getenv("HOME"); home && *home)
    return std::filesystem::path(home) / ".config" / "music-snatch" / "config";
  return std::filesystem::current_path() / "music-snatch.conf";
}

DownloadOptions load_options(const std::filesystem::path &path) {
  DownloadOptions o;
  o.out_dir = default_music_dir(); // дефолты, если файла нет

  std::ifstream in(path);
  if (!in)
    return o; // нет файла — вернуть дефолты

  std::string line;
  while (std::getline(in, line)) {
    auto eq = line.find('=');
    if (eq == std::string::npos)
      continue;
    std::string key = line.substr(0, eq);
    std::string val = line.substr(eq + 1);

    if (key == "out_dir")
      o.out_dir = val;
    else if (key == "cookies_browser")
      o.cookies_browser = val;
    else if (key == "search_prefix")
      o.search_prefix = val;
    else if (key == "archive")
      o.archive = val;
  }
  return o;
}

void save_options(const DownloadOptions &o, const std::filesystem::path &path) {
  std::error_code ec;
  std::filesystem::create_directories(path.parent_path(), ec);

  std::ofstream out(path);
  if (!out)
    return;
  out << "out_dir=" << o.out_dir.string() << "\n"
      << "cookies_browser=" << o.cookies_browser << "\n"
      << "search_prefix=" << o.search_prefix << "\n"
      << "archive=" << o.archive.string() << "\n";
}
