#include "utils.hpp"

#include <fstream>
#include <stdexcept>

namespace utils {

std::string read_file(const std::filesystem::path &filepath,
                      bool strip_newlines) {
  std::ifstream in(filepath, std::ios::binary | std::ios::ate);
  if (!in)
    throw std::runtime_error("failed to open file: " + filepath.string());

  std::string s(static_cast<std::size_t>(in.tellg()), '\0');
  in.seekg(0);
  if (!in.read(s.data(), static_cast<std::streamsize>(s.size())))
    throw std::runtime_error("failed to read file: " + filepath.string());

  if (strip_newlines)
    std::erase_if(s, [](char c) { return c == '\n' || c == '\r'; });

  return s;
}

std::vector<std::string> read_lines(const std::filesystem::path &filepath) {
  std::ifstream in(filepath);
  if (!in)
    throw std::runtime_error("failed to open file: " + filepath.string());

  std::vector<std::string> lines;

  for (std::string line; std::getline(in, line);)
    lines.push_back(std::move(line));
  return lines;
}

std::vector<std::vector<char>>
read_grid(const std::filesystem::path &filepath) {
  std::ifstream in(filepath);
  if (!in)
    throw std::runtime_error("failed to open file: " + filepath.string());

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

std::vector<std::string> split_on(const std::string &input, const char &delim) {
  std::vector<std::string> result;
  std::string temp_holder;

  for (char c : input) {
    if (c == '\n')
      break;
    if (c == delim) {
      result.push_back(temp_holder);
      temp_holder.clear();
    } else {
      temp_holder.push_back(c);
    }
  }
  result.push_back(temp_holder);

  return result;
}
} // namespace utils
