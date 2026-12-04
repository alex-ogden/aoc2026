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
  struct day3::Coordinate first_tree;
  size_t num_squares{0};

  for (auto const &[y, line] : std::views::enumerate(map)) {
    first_tree.y = y;
    for (auto const &[x, c] : std::views::enumerate(line)) {
      first_tree.x = x;

      if (c != '#')
        continue;
      num_squares += check_for_square(first_tree, map, 1);
    }
  }

  std::println("Day 3 :: Part 1: {}", num_squares);
}

void day3::solve_part2(const std::vector<std::vector<char>> &map) {
  struct day3::Coordinate first_tree;
  size_t num_squares{0};

  for (auto const &[y, line] : std::views::enumerate(map)) {
    first_tree.y = y;
    for (auto const &[x, c] : std::views::enumerate(line)) {
      first_tree.x = x;

      if (c != '#')
        continue;
      num_squares += check_for_square(first_tree, map, 2);
    }
  }

  std::println("Day 3 :: Part 2: {}", num_squares);
}

// Helper functions
size_t day3::check_for_square(const day3::Coordinate &first_tree,
                              const std::vector<std::vector<char>> &map,
                              size_t part) {
  size_t num_squares{0};
  // Check for the next tree
  for (size_t x = first_tree.x + 1; x < map[first_tree.y].size(); ++x) {

    // PART 2 ONLY: Check for rotated squares by checking the whole column for
    // each x movement
    if (part == 2) {
      for (size_t y = first_tree.y + 1; y < map.size(); ++y) {
        // Skip non-trees
        if (map[y][x] != '#')
          continue;

        // If a tree is found, get it's delta from the current tree's
        // coordinates
        struct day3::Delta directional_distance{x - first_tree.x,
                                                y - first_tree.y};

        struct Coordinate third_tree{first_tree.x - directional_distance.y,
                                     first_tree.y + directional_distance.x};
        struct Coordinate fourth_tree{x - directional_distance.y,
                                      y + directional_distance.x};
        // Bounds check
        if (third_tree.y >= map.size() || fourth_tree.y >= map.size() ||
            third_tree.x >= map[0].size() || fourth_tree.x >= map[0].size())
          continue;

        // Now check for the other two trees
        if (map[third_tree.y][third_tree.x] != '#')
          continue;
        if (map[fourth_tree.y][fourth_tree.x] != '#')
          continue;

        num_squares++;
      }
    }

    // Now work on non-rotated trees
    if (map[first_tree.y][x] != '#')
      continue;

    size_t distance = x - first_tree.x;
    // Ensure we're not about to check out-of-bounds
    if (first_tree.y + distance >= map[first_tree.y].size() ||
        first_tree.x + distance >= map.size())
      continue;

    // Check for other two corners of the square of trees

    // Skip this tree if either of the two other corners aren't also trees
    if (map[first_tree.y + distance][first_tree.x] != '#')
      continue;
    if (map[first_tree.y + distance][first_tree.x + distance] != '#')
      continue;

    // If we've not skipped by now, we have a square
    num_squares++;

    // Now we have to check (for part 2) for other squares
  }

  return num_squares;
}
