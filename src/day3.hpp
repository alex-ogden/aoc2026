#include "utils.hpp"

namespace day3 {
struct Coordinate {
  size_t x, y;
};

// Holds the distance (both x and y) between two trees (used for part 2)
struct Delta {
  size_t x, y;
};

size_t check_for_square(const day3::Coordinate &first_tree,
                        const std::vector<std::vector<char>> &map, size_t part);
int part1();
int part2();
void solve_part1(const std::vector<std::vector<char>> &map);
void solve_part2(const std::vector<std::vector<char>> &map);
} // namespace day3
