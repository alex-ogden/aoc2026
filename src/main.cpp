#include "day1.hpp"
#include "utils.hpp"
#include <print>

int main(void) {
  std::println(stdout, "-----------------------------");
  std::println(stdout, "*** Advent of Code - 2026 ***");
  std::println(stdout, "-----------------------------");

  // Call each day individually
  day1::part1();
  day1::part2();

  // Exit
  return 0;
}
