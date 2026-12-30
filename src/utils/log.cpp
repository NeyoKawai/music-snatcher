#include "log.hpp"
#include <fstream>
#include <string>

void log_success(std::string success_song) {
  std::ofstream log_file("success_log.txt", std::ios::app);
  log_file << success_song << '\n';
  log_file.close();
}

void log_failed(std::string failed_song) {
  std::ofstream log_file("error_log.txt", std::ios::app);
  log_file << failed_song << '\n';
  log_file.close();
}
