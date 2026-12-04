#include "day1.hpp"
#include <algorithm>
#include <map>
#include <print>
#include <string>

const std::filesystem::path filepath = "inputs/day1/input.txt";

int day1::part1() {
  auto lines = utils::read_lines(filepath);

  day1::solve_part1(lines);
  return 0;
}

int day1::part2() {
  auto lines = utils::read_lines(filepath);

  day1::solve_part2(lines);
  return 0;
}

void day1::solve_part1(const std::vector<std::string> &lines) {
  int total{1};
  std::map<std::string, int> number_count;

  for (const auto &line : lines) {
    if (line.empty() ||
        (!std::isdigit(static_cast<unsigned char>(line[0])) && line[0] != '-'))
      continue;
    number_count[line] += 1;
  }

  std::vector<std::pair<std::string, int>> top_three(3);

  // Store top three elements from number_count in top_three
  std::partial_sort_copy(
      number_count.begin(), number_count.end(), top_three.begin(),
      top_three.end(),
      [](const auto &a, const auto &b) { return a.second > b.second; });

  for (const auto &[num, occurences] : top_three) {
    total *= std::stoi(num);
  }

  std::println("Day 1 :: Part 1: {}", total);
}

void day1::solve_part2(const std::vector<std::string> &lines) {
  int total{1};
  std::map<std::string, int> number_count;

  for (const auto &line : lines) {
    if (line.empty() ||
        (!std::isdigit(static_cast<unsigned char>(line[0])) && line[0] != '-'))
      continue;
    number_count[line] += 1;
  }

  std::vector<std::pair<std::string, int>> bottom_three(3);

  // Store top three elements from number_count in bottom_three
  std::partial_sort_copy(
      number_count.begin(), number_count.end(), bottom_three.begin(),
      bottom_three.end(),
      [](const auto &a, const auto &b) { return a.second < b.second; });

  for (const auto &[num, occurences] : bottom_three) {
    total *= std::stoi(num);
  }

  std::println("Day 1 :: Part 2: {}", total);
}
