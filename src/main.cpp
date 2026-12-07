#include "day1.hpp"
#include "day2.hpp"
#include "day3.hpp"
#include "day4.hpp"
#include "day5.hpp"
#include "day6.hpp"
#include "day7.hpp"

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
  day4::part1();
  day4::part2();
  day5::part1();
  day5::part2();
  day6::part1();
  day6::part2();
  day7::part1();
  day7::part2();

  // Exit
  return 0;
}
