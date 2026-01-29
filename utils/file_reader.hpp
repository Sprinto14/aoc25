#pragma once

#include <vector>
#include <string>

std::string get_file_path(int argc, char *argv[]);
std::vector<std::string> read_file(std::string file_path);
