#include <fstream>
#include <netdb.h>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

#include "downloader.h"

bool can_resolve(const char *host) {
  addrinfo *res = nullptr;
  int rc = getaddrinfo(host, "443", nullptr, &res);
  if (rc == 0)
    freeaddrinfo(res);
  return rc == 0;
}

std::vector<std::string> read_lines(const std::string &path) {
  std::vector<std::string> lines;
  std::ifstream file(path);
  std::string line;
  while (std::getline(file, line)) {
    if (!line.empty())
      lines.push_back(line);
  }
  return lines;
}

int download(const std::string &name, const std::string &out_dir) {
  std::vector<std::string> args = {"yt-dlp",
                                   "-P",
                                   out_dir,
                                   "-f",
                                   "bestaudio",
                                   "-x",
                                   "--audio-format",
                                   "best",
                                   "--embed-metadata",
                                   "--embed-thumbnail",
                                   "--cookies-from-browser",
                                   "firefox",
                                   "-o",
                                   "%(artist)s - %(title)s",
                                   name};
  std::vector<char *> argv;
  for (auto &a : args)
    argv.push_back(a.data());
  argv.push_back(nullptr);
  pid_t pid = fork();
  if (pid == 0) {
    execvp(argv[0], argv.data());
    _exit(127);
  }
  int status = 0;
  waitpid(pid, &status, 0);
  return WEXITSTATUS(status);
}
