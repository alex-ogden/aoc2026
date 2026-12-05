#pragma once

#include <algorithm>
#include <filesystem>
#include <string>
#include <unordered_set>
#include <vector>

namespace utils {

// Reads file into a string
std::string read_file(const std::filesystem::path &filepath,
                      bool strip_newlines = false);

// Reads file into a vector of strings (per line)
std::vector<std::string> read_lines(const std::filesystem::path &filepath);

std::vector<std::vector<char>> read_grid(const std::filesystem::path &filepath);

std::string get_unique_chars(const std::string &input);

std::string strip_char(const std::string &input, const char &character);

std::string replace_char(const std::string &input, const char &target,
                         const char &replacement);

std::vector<std::string> split_on(const std::string &input, const char &delim);
} // namespace utils
