#include "utils.hpp"
#include <expected>
#include <system_error>

std::expected<std::string, std::error_code>
read_file(const std::filesystem::path &filepath) {
  std::ifstream in(filepath, std::ios::binary | std::ios::ate);
  if (!in)
    return std::unexpected(
        std::make_error_code(std::errc::no_such_file_or_directory));

  std::string s(static_cast<std::size_t>(in.tellg()), '\0');
  in.seekg(0);
  if (!in.read(s.data(), static_cast<std::streamsize>(s.size())))
    return std::unexpected(std::make_error_code(std::errc::io_error));

  return s;
}
std::expected<std::vector<std::string>, std::error_code>
read_lines(const std::filesystem::path &filepath) {
  std::ifstream in(filepath);
  if (!in) {
    return std::unexpected(std::error_code(errno, std::generic_category()));
  }

  std::vector<std::string> lines;

  for (std::string line; std::getline(in, line);)
    lines.push_back(std::move(line));
  return lines;
}

std::expected<std::vector<std::vector<char>>, std::error_code>
read_grid(const std::filesystem::path &filepath) {
  std::ifstream in(filepath);
  if (!in) {
    return std::unexpected(std::error_code(errno, std::generic_category()));
  }

  std::vector<std::vector<char>> grid;

  for (std::string line; std::getline(in, line);) {
    std::vector<char> lineVec;
    for (const char c : line) {
      lineVec.push_back(c);
    }
    grid.push_back(lineVec);
  }

  return grid;
}
