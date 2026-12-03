/*
 * I've made use of structs to hold the coordinates of potential trees
 * to make the code cleaner and easier to read, however this (probably)
 * does effect performance to some extent as there's a lot of allocation
 * happening on each check of a cell
 */

#include "day3.hpp"
#include <print>
#include <ranges>
#include <vector>

const std::filesystem::path filepath = "inputs/day3/input.txt";

int day3::part1() {
  auto map = read_grid(filepath);
  if (!map) {
    std::println(stderr, "Day 3 :: Part 1 :: ERROR: read_grid({}): {}",
                 filepath.string(), map.error().message());
    return 1;
  }

  day3::solve_part1(map.value());
  return 0;
}

int day3::part2() {
  auto map = read_grid(filepath);
  if (!map) {
    std::println(stderr, "Day 3 :: Part 1 :: ERROR: read_grid({}): {}",
                 filepath.string(), map.error().message());
    return 1;
  }

  day3::solve_part2(map.value());
  return 0;
}

void day3::solve_part1(const std::vector<std::vector<char>> &map) {
  struct day3::Coordinate firstTree;
  size_t numSquares{0};

  for (auto const &[y, line] : std::views::enumerate(map)) {
    firstTree.y = y;
    for (auto const &[x, c] : std::views::enumerate(line)) {
      firstTree.x = x;

      if (c != '#')
        continue;
      numSquares += checkForSquare(firstTree, map, 1);
    }
  }

  std::println("Day 3 :: Part 1: {}", numSquares);
}

void day3::solve_part2(const std::vector<std::vector<char>> &map) {
  struct day3::Coordinate firstTree;
  size_t numSquares{0};

  for (auto const &[y, line] : std::views::enumerate(map)) {
    firstTree.y = y;
    for (auto const &[x, c] : std::views::enumerate(line)) {
      firstTree.x = x;

      if (c != '#')
        continue;
      numSquares += checkForSquare(firstTree, map, 2);
    }
  }

  std::println("Day 3 :: Part 2: {}", numSquares);
}

// Helper functions
size_t day3::checkForSquare(const day3::Coordinate &firstTree,
                            const std::vector<std::vector<char>> &map,
                            size_t part) {
  size_t numSquares{0};
  // Check for the next tree
  for (size_t x = firstTree.x + 1; x < map[firstTree.y].size(); ++x) {

    // PART 2 ONLY: Check for rotated squares by checking the whole column for
    // each x movement
    if (part == 2) {
      for (size_t y = firstTree.y + 1; y < map.size(); ++y) {
        // Skip non-trees
        if (map[y][x] != '#')
          continue;

        // If a tree is found, get it's delta from the current tree's
        // coordinates
        struct day3::Delta directional_distance{x - firstTree.x,
                                                y - firstTree.y};

        struct Coordinate thirdTree{firstTree.x - directional_distance.y,
                                    firstTree.y + directional_distance.x};
        struct Coordinate fourthTree{x - directional_distance.y,
                                     y + directional_distance.x};
        // Bounds check
        if (thirdTree.y >= map.size() || fourthTree.y >= map.size() ||
            thirdTree.x >= map[0].size() || fourthTree.x >= map[0].size())
          continue;

        // Now check for the other two trees
        if (map[thirdTree.y][thirdTree.x] != '#')
          continue;
        if (map[fourthTree.y][fourthTree.x] != '#')
          continue;

        numSquares++;
      }
    }

    // Now work on non-rotated trees
    if (map[firstTree.y][x] != '#')
      continue;

    size_t distance = x - firstTree.x;
    // Ensure we're not about to check out-of-bounds
    if (firstTree.y + distance >= map[firstTree.y].size() ||
        firstTree.x + distance >= map.size())
      continue;

    // Check for other two corners of the square of trees

    // Skip this tree if either of the two other corners aren't also trees
    if (map[firstTree.y + distance][firstTree.x] != '#')
      continue;
    if (map[firstTree.y + distance][firstTree.x + distance] != '#')
      continue;

    // If we've not skipped by now, we have a square
    numSquares++;

    // Now we have to check (for part 2) for other squares
  }

  return numSquares;
}
