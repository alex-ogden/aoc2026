#include <algorithm>
#include <expected>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>
#include <unordered_set>
#include <vector>

// Reads file into a string
std::expected<std::string, std::error_code>
read_file(const std::filesystem::path &filepath);

// Reads file into a vector of strings (per line)
std::expected<std::vector<std::string>, std::error_code>
read_lines(const std::filesystem::path &filepath);

std::expected<std::vector<std::vector<char>>, std::error_code>
read_grid(const std::filesystem::path &filepath);

std::string get_unique_chars(const std::string &input);

std::string strip_char(const std::string &input, const char &character);

std::string replace_char(const std::string &input, const char &target,
                         const char &replacement);
