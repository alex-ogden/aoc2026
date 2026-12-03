#include "day1.hpp"
#include "day2.hpp"
#include "day3.hpp"

#include "utils.hpp"
#include <print>

int main(void) {
  std::println(stdout, "-----------------------------");
  std::println(stdout, "*** Advent of Code - 2026 ***");
  std::println(stdout, "-----------------------------");

  // Call each day individually
  day1::part1();
  day1::part2();
  day2::part1();
  day2::part2();
  day3::part1();
  day3::part2();

  // Exit
  return 0;
}
