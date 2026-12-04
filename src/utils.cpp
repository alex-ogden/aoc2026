#include "utils.hpp"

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
    std::vector<char> line_vec;
    for (const char c : line) {
      line_vec.push_back(c);
    }
    grid.push_back(line_vec);
  }

  return grid;
}

std::string get_unique_chars(const std::string &input) {
  std::string result;
  std::unordered_set<char> seen;

  for (char c : input)
    if (seen.insert(c).second)
      result += c;

  return result;
}

std::string strip_char(const std::string &input, const char &character) {
  std::string result;
  for (char c : input)
    if (c != character)
      result += c;

  return result;
}

std::string replace_char(const std::string &input, const char &target,
                         const char &replacement) {
  std::string result;
  for (char c : input) {
    if (c == target) {
      result += replacement;
    } else {
      result += c;
    }
  }
  return result;
}
