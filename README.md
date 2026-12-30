# Music Snatcher

A lightweight terminal-based music downloader written in **C++20** using **ncurses** and **yt-dlp**.

Music Snatcher provides a simple TUI for managing music downloads from supported platforms without having to manually work with yt-dlp commands.

Feel free to change some flags of yt-dlp in src/download/downloader.cpp

## Features

- **Terminal UI** — navigate through the application using an ncurses interface.
- **Multiple sources** — search for music on:
  - YouTube
  - SoundCloud
  - YouTube Music
- **Configurable settings**:
  - Preferred music source
  - Browser cookies for authenticated downloads
  - Output directory
- **Music list** — manage a list of tracks to download.
- **Metadata and thumbnails** — embed available metadata and cover art into downloaded audio files.
- **Sequential downloads** — process tracks from the music list one by one.
- **Log files** - two log files with info for each music track
- **Links support** - just put links in music_list.txt

Requirements

    Linux

    C++ compiler with C++20 support

    CMake

    ncurses

    yt-dlp

    FFmpeg

FFmpeg is required by yt-dlp for audio extraction and conversion.
## Installation
FIRST OF ALL U MAY ALWAYS JUST DOWNLOAD RELEASE FILE!!

1. Install dependencies

Choose the instructions for your distribution.
## Arch Linux

sudo pacman -S --needed base-devel cmake ncurses ffmpeg yt-dlp

## Debian / Ubuntu

sudo apt update
sudo apt install build-essential cmake libncurses-dev ffmpeg yt-dlp

## Fedora

sudo dnf install gcc-c++ cmake ncurses-devel

FFmpeg availability depends on your enabled repositories. You may need to enable RPM Fusion to install it.
openSUSE

sudo zypper install gcc-c++ cmake ncurses-devel

FFmpeg availability may depend on your enabled repositories. The Packman repository is commonly used for multimedia packages.
Alpine Linux

sudo apk update
sudo apk add build-base cmake ncurses-dev ffmpeg yt-dlp

Installing yt-dlp manually

If your distribution does not provide yt-dlp, or its package is outdated, you can install the official standalone binary:

mkdir -p ~/.local/bin

curl -L https://github.com/yt-dlp/yt-dlp/releases/latest/download/yt-dlp \
    -o ~/.local/bin/yt-dlp

chmod a+rx ~/.local/bin/yt-dlp

Make sure ~/.local/bin is included in your PATH.

Official installation instructions: https://github.com/yt-dlp/yt-dlp/wiki/Installation
2. Clone the repository

git clone https://github.com/NeyoKawai/music-snatcher.git
cd music-snatcher

3. Build

cmake -S . -B build
cmake --build build

4. Run

./build/snatcher
## Usage

After launching Music Snatcher, you will be greeted by the main menu.

### Main menu

- **Start** — begin processing the music list.
- **Settings** — configure the download source, browser cookies and output directory.
- **Music List** — open the track list in an external text editor.
- **Exit** — close the application.

### Music list

Tracks are specified in `music_list.txt`, with one search query per line.

Example:

```text
KEYGEN CHURCH - Tenebre Rosso Sangue
Farewell Lena Raine
```

Lines beginning with `#` are treated as comments. Empty lines are ignored.

```text
# Electronic
Carpenter Brut - Turbo Killer

# Game soundtracks
M|O|O|N - Hydrogen
```

Music Snatcher passes each query to yt-dlp using the selected source.

### Settings

The Settings menu allows you to configure:

| Setting | Description |
|---|---|
| Source | Select YouTube, SoundCloud or YouTube Music |
| Browser | Select the browser used to retrieve cookies |
| Output directory | Choose where downloaded audio files are stored |

Browser cookies can be useful when a platform requires authentication.

## Download format
The output filename template is:

```text
%(artist,uploader)s - %(title)s.%(ext)s
```

The output directory is configurable through the Settings menu.

## Project structure

```text
music-snatcher/
├── src/
│   ├── config/
│   ├── download/
│   ├── ui/
│   ├── utils/
│   └── main.cpp
├── headers/
├── CMakeLists.txt
└── music_list.txt
```

## To do
 1. more sources
 2. better user expirience

## License

MIT
