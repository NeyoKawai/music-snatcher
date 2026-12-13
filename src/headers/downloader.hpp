#pragma once
#include <filesystem>
#include <string>
#include <vector>

struct DownloadOptions {
  std::filesystem::path out_dir;
  std::string cookies_browser;
  std::string search_prefix;
  std::filesystem::path archive = "archive.txt";
};

bool can_resolve(const std::string &host);
std::vector<std::string> read_lines(const std::filesystem::path &path);
bool is_url(const std::string &s);
int download(const std::string &query, const DownloadOptions &opts);
