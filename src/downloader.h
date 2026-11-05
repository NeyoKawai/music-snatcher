#pragma once
#include <filesystem>
#include <string>
#include <vector>

struct DownloadOptions {
  std::filesystem::path out_dir;
  std::string cookies_browser = "firefox";
  std::string search_prefix1 = "ytsearch1:";
  std::string search_prefix2 = "scsearch1:";
  std::filesystem::path archive = "archive.txt";
};

bool can_resolve(const std::string &host);
std::vector<std::string> read_lines(const std::filesystem::path &path);
int download(const std::string &query, const DownloadOptions &opts);
