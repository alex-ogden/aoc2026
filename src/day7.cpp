#include "day7.hpp"
#include "utils.hpp"

const std::filesystem::path filepath = "inputs/day7/input.txt";

int day7::part1() {
  auto input = utils::read_lines(filepath);
  solve_part1(input);
  return 0;
}

int day7::part2() { return 0; }

day7::Line parse_line_type(const std::string &line_content) {
  day7::Line line;
  line.line_content = line_content;

  if (line_content.contains("is between")) {
    line.line_type = day7::Between;
  } else if (line_content.contains("is at")) {
    line.line_type = day7::Direct;
  } else {
    line.line_type = day7::Relative;
  }

  return line;
}

void day7::solve_part1(const std::vector<std::string> &input) {
  // Coordinates to track where we are (??)
  DirectCoordinates current_coordinates;

  // Start by finding SHOVEL line and work backwards
  day7::Line shovel_line;
  for (const std::string &line : input) {
    if (utils::split_on(line, ' ')[0] == "SHOVEL") {
      shovel_line = parse_line_type(line);
    }
  }

  // Find first line going off SHOVEL instructions
  // We know (from looking at the input) that SHOVEL is relative
  // coordinates, so Relative line_type
  std::vector<std::string> split_shovel_line =
      utils::split_on(shovel_line.line_content, ' ');
  std::string shovel_relative_coordinates = split_shovel_line[2];
  std::string shovel_relative_to = split_shovel_line[4];

  shovel_line.relative_coordinates.x =
      std::stoi(utils::split_on(shovel_relative_coordinates, ',')[0]);
  shovel_line.relative_coordinates.y =
      std::stoi(utils::split_on(shovel_relative_coordinates, ',')[1]);
  shovel_line.relative_coordinates.relative_to = split_shovel_line[4];
}

void day7::solve_part2() {
  // std::println(stdout, "Day 7 :: Part 2: {}", );
}
