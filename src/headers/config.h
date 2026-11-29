#pragma once
#include "downloader.h"
#include "options.h"
#include <filesystem>
// Куда сохранять по умолчанию: $XDG_MUSIC_DIR, иначе $HOME/Music,
// иначе ./Music (если HOME не задан — например, в контейнере).
std::filesystem::path default_music_dir();
std::filesystem::path default_config_path();
// config.h
void save_options(const DownloadOptions &opts,
                  const std::filesystem::path &path);
DownloadOptions load_options(const std::filesystem::path &path);
