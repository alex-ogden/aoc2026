#include <expected>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>
#include <vector>

// Reads file into a string
std::expected<std::string, std::error_code>
read_file(const std::filesystem::path &filepath);

// Reads file into a vector of strings (per line)
std::expected<std::vector<std::string>, std::error_code>
read_lines(const std::filesystem::path &filepath);

std::expected<std::vector<std::vector<char>>, std::error_code>
read_grid(const std::filesystem::path &filepath);
