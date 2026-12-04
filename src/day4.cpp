#include "day4.hpp"

#include <cstdlib>
#include <print>
#include <string>
#include <unordered_set>

const std::filesystem::path filepath = "inputs/day4/input.txt";

int day4::part1() {
  auto barcodes = read_lines(filepath);
  if (!barcodes) {
    std::println(stderr, "Day 4 :: Part 1 :: ERROR: read_lines({}): {}",
                 filepath.string(), barcodes.error().message());
  }

  day4::solve_part1(barcodes.value());
  return 0;
}

int day4::part2() {
  auto big_barcode = read_file(filepath);
  if (!big_barcode) {
    std::println(stderr, "Day 4 :: Part 1 :: ERROR: read_lines({}): {}",
                 filepath.string(), big_barcode.error().message());
  }

  big_barcode.value() = strip_char(big_barcode.value(), '\n');

  day4::solve_part2(big_barcode.value());
  return 0;
}

void day4::solve_part1(std::vector<std::string> &barcodes) {
  int total_instructions{0};

  for (std::string &barcode : barcodes) {
    int instructions;
    bool is_solved = false;

    while (!is_solved) {
      for (int step{1}; step <= barcode.length(); ++step) {
        instructions = step;
        std::vector<std::vector<char>> grid(step);
        bool invalid = false;
        for (size_t i{0}; i < barcode.length(); ++i) {
          grid[i % step].push_back(barcode[i]);
        }

        for (std::vector<char> line : grid) {
          std::unordered_set<char> seen;
          for (char c : line) {
            if (c == '?')
              continue;
            if (seen.empty() || seen.contains(c)) {
              seen.insert(c);
              continue;
            }
            invalid = true;
          }
        }
        if (!invalid) {
          is_solved = true;
          break;
        }
      }
    }
    total_instructions += instructions;
  }

  std::println(stdout, "Day 4 :: Part 1: {}", total_instructions);
}

void day4::solve_part2(const std::string &big_barcode) {
  int total_instructions{0};

  int instructions;
  bool is_solved = false;

  while (!is_solved) {
    for (int step{1}; step <= big_barcode.length(); ++step) {
      instructions = step;
      std::vector<std::vector<char>> grid(step);
      bool invalid = false;
      for (size_t i{0}; i < big_barcode.length(); ++i) {
        grid[i % step].push_back(big_barcode[i]);
      }

      for (std::vector<char> line : grid) {
        std::unordered_set<char> seen;
        for (char c : line) {
          if (c == '?')
            continue;
          if (seen.empty() || seen.contains(c)) {
            seen.insert(c);
            continue;
          }
          invalid = true;
        }
      }
      if (!invalid) {
        is_solved = true;
        break;
      }
    }
  }
  total_instructions += instructions;

  std::println(stdout, "Day 4 :: Part 2: {}", total_instructions);
}
