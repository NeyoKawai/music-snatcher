#pragma once
#include <string>
#include <vector>
int download(const std::string &name, const std::string &path);
bool can_resolve(const char *host);
std::vector<std::string> read_lines(const std::string &path);
