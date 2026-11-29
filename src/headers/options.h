#pragma once
#include "config.h"
#include "downloader.h"
// Показывает интерактивный визард настройки.
// Возвращает заполненный DownloadOptions; при отмене (ESC) —
// объект с дефолтами из default_music_dir().
DownloadOptions configure();
