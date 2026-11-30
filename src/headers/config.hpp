#pragma once
#include "downloader.hpp"
#include <filesystem>
std::filesystem::path default_music_dir();
std::filesystem::path default_config_path();
void save_options(const DownloadOptions &opts,
                  const std::filesystem::path &path);
DownloadOptions load_options(const std::filesystem::path &path);
