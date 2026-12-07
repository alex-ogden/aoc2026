#include "utils.hpp"
#include <complex>

namespace day7 {
enum LineType {
  Relative,
  Between,
  Direct,
};

struct DirectCoordinates {
  int x, y;
};

struct RelativeCoordinates {
  int x, y;
  std::string relative_to;
};

struct BetweenTargets {
  std::string t1, t2;
};

struct Line {
  std::string line_content;
  LineType line_type;

  // If line_type is Direct
  DirectCoordinates direct_coordinates;
  // If line_type is Relative
  RelativeCoordinates relative_coordinates;
  // If line_type is Between
  BetweenTargets between_targets;
};

Line parse_line_type(const std::string &line_content);

int part1();
int part2();
void solve_part1(const std::vector<std::string> &input);
void solve_part2();
} // namespace day7
