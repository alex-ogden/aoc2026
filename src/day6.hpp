#include "utils.hpp"
#include <set>

namespace day6 {
struct Light {
  std::string id;
  std::set<std::string> connections;
};

int part1();
int part2();
void solve_part1(const std::vector<std::string> &input);
void solve_part2(const std::vector<std::string> &input);
} // namespace day6
