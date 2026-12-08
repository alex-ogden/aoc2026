#include "day7.hpp"
#include "utils.hpp"
#include <print>
#include <string>
#include <unordered_map>
#include <utility>
#include <variant>

const std::filesystem::path filepath = "inputs/day7/input.txt";

// Our instruction map could hold either pairs of strings (for between
// instructions, e.g between "A" and "B") or it could hold a pair of integers
// (for direct and relative coordinates)
using PropertyType = std::variant<std::string, std::pair<int, int>,
                                  std::pair<std::string, std::string>>;

using InstructionMap = std::unordered_map<std::string, PropertyType>;

std::pair<int, int>
find_node(const std::string &node,
          const std::unordered_map<std::string, InstructionMap> &instructions) {
  auto it = instructions.find(node);
  if (it == instructions.end())
    // Key doesn't exist (this won't happen, hopefully)
    return std::make_pair(0, 0);

  const auto &properties = it->second;

  std::string type = std::get<std::string>(properties.at("type"));
  if (type == "direct") {
    return std::get<std::pair<int, int>>(properties.at("location"));
  }
  if (type == "between") {
    std::pair<std::string, std::string> parents =
        std::get<std::pair<std::string, std::string>>(properties.at("parents"));
    std::pair<int, int> parent_1_coords =
        find_node(parents.first, instructions);
    std::pair<int, int> parent_2_coords =
        find_node(parents.second, instructions);
    int coord_x = (parent_1_coords.first + parent_2_coords.first) / 2;
    int coord_y = (parent_1_coords.second + parent_2_coords.second) / 2;
    return std::make_pair(coord_x, coord_y);
  } else {
    std::string from = std::get<std::string>(properties.at("from"));
    std::pair<int, int> from_coords = find_node(from, instructions);
    std::pair<int, int> offset =
        std::get<std::pair<int, int>>(properties.at("offset"));
    int coord_x = from_coords.first + offset.first;
    int coord_y = from_coords.second + offset.second;
    return std::make_pair(coord_x, coord_y);
  }
}

int day7::part1() {
  auto input = utils::read_lines(filepath);
  solve_part1(input);
  return 0;
}

int day7::part2() { return 0; }

void day7::solve_part1(const std::vector<std::string> &input) {
  // E is at 10379,13888
  // G is +0,-0 from H
  // SHOVEL is between F and C
  std::unordered_map<std::string, InstructionMap> instructions;
  for (const std::string &line : input) {
    std::vector<std::string> parts = utils::split_on(line, ' ');

    if (parts[2] == "at") {
      // Direct coordinates
      std::vector<std::string> coordinates = utils::split_on(parts[3], ',');
      int coord_x = std::stoi(coordinates[0]);
      int coord_y = std::stoi(coordinates[1]);
      instructions[parts[0]]["type"] = "direct";
      instructions[parts[0]]["location"] = std::make_pair(coord_x, coord_y);
    } else if (parts[2] == "between") {
      // Between
      std::pair<std::string, std::string> parents =
          std::make_pair(parts[3], parts[5]);
      instructions[parts[0]]["type"] = "between";
      instructions[parts[0]]["parents"] = parents;
    } else {
      // Relative coordinates / offsets
      std::vector<std::string> coordinates = utils::split_on(parts[2], ',');
      int coord_x = std::stoi(coordinates[0]);
      int coord_y = std::stoi(coordinates[1]);
      instructions[parts[0]]["type"] = "offset";
      instructions[parts[0]]["offset"] = std::make_pair(coord_x, coord_y);
      instructions[parts[0]]["from"] = parts[4];
    }
  }

  std::pair<int, int> shovel_coords = find_node("SHOVEL", instructions);
  std::println(stdout, "Day 7 :: Part 1: {},{}", shovel_coords.first,
               shovel_coords.second);
}

void day7::solve_part2() {
  // std::println(stdout, "Day 7 :: Part 2: {}", );
}
