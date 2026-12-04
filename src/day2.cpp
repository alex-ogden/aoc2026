#include "day2.hpp"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <filesystem>
#include <iterator>
#include <print>
#include <string>

const std::filesystem::path filepath = "inputs/day2/input.txt";

int day2::part1() {
  auto program = read_file(filepath);
  if (!program) {
    std::println(stderr, "Day 2 :: Part 1 :: ERROR: read_file({}): {}",
                 filepath.string(), program.error().message());
    return 1;
  }

  day2::solve_part1(program.value());
  return 0;
}

int day2::part2() {
  auto program = read_file(filepath);
  if (!program) {
    std::println(stderr, "Day 2 :: Part 2:: ERROR: read_file({}): {}",
                 filepath.string(), program.error().message());
    return 1;
  }

  day2::solve_part2(program.value());
  return 0;
}

void day2::solve_part1(std::string &program) {
  // Remove trailing whitespace
  program.pop_back();
  std::vector<char> waypoints = {'r', 'o', 'y', 'g', 'b', 'v'};
  int wp_index{0};
  int distance{0};

  for (const char &instr : program) {
    // Find the index of our target waypoint
    auto it = std::find(waypoints.begin(), waypoints.end(), instr);
    auto target_wp_index = std::distance(waypoints.begin(), it);

    if (target_wp_index == wp_index) {
      distance += waypoints.size();
    } else if (target_wp_index > wp_index) {
      distance += target_wp_index - wp_index;
    } else {
      distance += (target_wp_index - wp_index) + waypoints.size();
    }

    wp_index = target_wp_index;
  }

  std::println("Day 2 :: Part 1: {}", distance);
}

void day2::solve_part2(std::string &program) {
  // Remove trailing whitespace
  program.pop_back();
  std::vector<char> waypoints = {'r', 'o', 'y', 'g', 'b', 'v'};

  // To make the longest path possible, we have to arrange the program to
  // (ideally) go to the same waypoint as we're currently on if not the one
  // that's furthest from us, which happens to be our current waypoint index
  // (i.e 'r' == 0) - 1 (i.e when we run out of v's, the furthest distance would
  // be to the next 'b' - who's index is v's index - 1 in our waypoints)

  // Sort the program (all r's, then all v's, then all b's etc...), removing
  // each letter when we add it to the sorted string
  std::string sorted_program;
  std::vector<char> sorted_waypoints = {'r', 'v', 'b', 'g', 'y', 'o'};

  for (char waypoint : sorted_waypoints) {
    if (program.empty()) {
      break;
    }

    size_t index;
    while ((index = program.find(waypoint)) != std::string::npos) {
      sorted_program += program[index];
      program.erase(index, 1);
    }
  }

  // Now that we have our sorted program, we can work out the distance covered
  int wp_index{0};
  int distance{0};

  for (const char &instr : sorted_program) {
    // Find the index of our target waypoint
    auto it = std::find(waypoints.begin(), waypoints.end(), instr);
    auto target_wp_index = std::distance(waypoints.begin(), it);

    if (target_wp_index == wp_index) {
      distance += waypoints.size();
    } else if (target_wp_index > wp_index) {
      distance += target_wp_index - wp_index;
    } else {
      distance += (target_wp_index - wp_index) + waypoints.size();
    }

    wp_index = target_wp_index;
  }

  std::println("Day 2 :: Part 2: {}", distance);
}
