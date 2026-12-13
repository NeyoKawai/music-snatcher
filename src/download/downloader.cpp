#include "downloader.hpp"

#include <cerrno>
#include <cstring>
#include <fstream>
#include <iostream>
#include <netdb.h>
#include <spawn.h>
#include <stdexcept>
#include <sys/wait.h>
#include <unistd.h>

extern char **environ;

namespace {
int run_process(std::vector<std::string> args) {
  std::vector<char *> argv;
  for (auto &a : args)
    argv.push_back(a.data());
  argv.push_back(nullptr);

  pid_t pid;
  if (int rc =
          posix_spawnp(&pid, argv[0], nullptr, nullptr, argv.data(), environ);
      rc != 0) {
    throw std::runtime_error(std::string("can't start ") + argv[0] + ": " +
                             std::strerror(rc));
  }

  int status = 0;
  while (waitpid(pid, &status, 0) == -1) {
    if (errno != EINTR)
      return -1;
  }
  if (WIFEXITED(status))
    return WEXITSTATUS(status);
  if (WIFSIGNALED(status))
    return 128 + WTERMSIG(status);
  return -1;
}

std::string trim(const std::string &s) {
  const auto b = s.find_first_not_of(" \t\r\n");
  if (b == std::string::npos)
    return {};
  const auto e = s.find_last_not_of(" \t\r\n");
  return s.substr(b, e - b + 1);
}

} // namespace

bool can_resolve(const std::string &host) {
  addrinfo hints{};
  hints.ai_socktype = SOCK_STREAM;

  addrinfo *res = nullptr;
  const int rc = getaddrinfo(host.c_str(), nullptr, &hints, &res);
  if (rc == 0)
    freeaddrinfo(res);
  return rc == 0;
}

std::vector<std::string> read_lines(const std::filesystem::path &path) {
  std::ifstream file(path);
  if (!file)
    throw std::runtime_error("Can't open " + path.string() +
                             " (it must contain the track list)");

  std::vector<std::string> lines;
  std::string line;
  while (std::getline(file, line)) {
    line = trim(line);
    if (!line.empty() && line.front() != '#')
      lines.push_back(std::move(line));
  }
  return lines;
}

bool is_url(const std::string &s) {
  return s.rfind("http://", 0) == 0 || s.rfind("https://", 0) == 0;
}

int download(const std::string &query, const DownloadOptions &opts) {
  std::vector<std::string> args = {
      "yt-dlp",
      "-P",
      opts.out_dir.string(),
      "-x",
      "--audio-format",
      "best",
      "--embed-metadata",
      "--embed-thumbnail",
      "--no-overwrites",
      "-o",
      "%(artist,uploader)s - %(title)s.%(ext)s",
  };
  if (!opts.cookies_browser.empty()) {
    args.insert(args.end(), {"--cookies-from-browser", opts.cookies_browser});
  }

  const std::string target =
      is_url(query) ? query : (opts.search_prefix + query);
  args.push_back(target);

  return run_process(std::move(args));
}
