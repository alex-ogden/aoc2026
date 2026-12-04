#include "day4.hpp"

#include <cstdlib>
#include <print>
#include <string>

const std::filesystem::path filepath = "inputs/day4/input.txt";

static size_t find_min_instructions(const std::string &barcode) {
  // Maximum length of instruction is the size of the barcode
  size_t instructions = barcode.size();

  // Find the smallest valid instruction starting from 1 character
  for (size_t step{1}; step < instructions; ++step) {
    bool valid = true;
    for (size_t j{0}; j < step; ++j) {
      char expected = 0;
      for (size_t i{j}; i < instructions; i += step) {
        const char c = barcode[i];
        if (c == '?')
          continue;
        if (expected == 0)
          expected = c;
        else if (c != expected) {
          valid = false;
          break;
        }
      }
    }

    // No row had any conflicts, valid instruction found
    if (valid) {
      instructions = step;
      break;
    }
  }

  return instructions;
}

int day4::part1() {
  auto barcodes = utils::read_lines(filepath);

  day4::solve_part1(barcodes);
  return 0;
}

int day4::part2() {
  auto big_barcode = utils::read_file(filepath, true);

  day4::solve_part2(big_barcode);
  return 0;
}

void day4::solve_part1(std::vector<std::string> &barcodes) {
  size_t total_instructions{0};

  for (const std::string &barcode : barcodes) {
    size_t instructions = find_min_instructions(barcode);
    total_instructions += instructions;
  }
  std::println(stdout, "Day 4 :: Part 1: {}", total_instructions);
}

void day4::solve_part2(const std::string &big_barcode) {
  size_t instructions = find_min_instructions(big_barcode);
  std::println(stdout, "Day 4 :: Part 2: {}", instructions);
}

/*
 * Old Day 4 solution - similar (basically the same) as part 1
 *
 * Keeping it around for learning purposes :)
 */
// void day4::solve_part2(const std::string &big_barcode) {
//   size_t total_instructions{0};
//   size_t instructions;
//
//   for (size_t step{1}; step <= big_barcode.length(); ++step) {
//     instructions = step;
//     std::vector<std::vector<char>> grid(step);
//     bool invalid = false;
//     for (size_t i{0}; i < big_barcode.length(); ++i) {
//       grid[i % step].push_back(big_barcode[i]);
//     }
//
//     for (std::vector<char> line : grid) {
//       std::unordered_set<char> seen;
//       for (char c : line) {
//         if (c == '?')
//           continue;
//         if (seen.empty() || seen.contains(c)) {
//           seen.insert(c);
//           continue;
//         }
//         invalid = true;
//       }
//     }
//     if (!invalid) {
//       break;
//     }
//   }
//   total_instructions += instructions;
//
//   std::println(stdout, "Day 4 :: Part 2: {}", total_instructions);
// }
