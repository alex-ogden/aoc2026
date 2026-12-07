#include "day6.hpp"
#include "utils.hpp"
#include <cmath>
#include <print>
#include <string>
#include <unordered_map>
#include <vector>

const std::filesystem::path filepath = "inputs/day6/input.txt";

int day6::part1() {
  auto input = utils::read_lines(filepath);
  solve_part1(input);
  return 0;
}

int day6::part2() {
  auto input = utils::read_lines(filepath);
  solve_part2(input);
  return 0;
}

void day6::solve_part1(const std::vector<std::string> &input) {
  // Create a set of lights containing their connections
  std::unordered_map<std::string, std::vector<std::string>> lights;
  for (std::string line : input) {
    std::vector<std::string> parts = utils::split_on(line, '-');
    std::string light_id = parts[0];
    for (std::string neighbour : utils::split_on(parts[1], ',')) {
      lights[light_id].push_back(neighbour);
      lights[neighbour].push_back(light_id);
    }
  }

  std::println("Num lights: {}", lights.size());

  // Now find all lights with less than 4 connections (edge lights) and remove
  // them
  while (lights.size() > 1) {
    std::unordered_set<std::string> to_remove;
    for (const auto &[light_id, neighbours] : lights) {
      if (neighbours.size() < 4) {
        // Mark for removal
        to_remove.insert(light_id);
      }
    }

    if (to_remove.size() == lights.size()) {
      to_remove.erase(to_remove.begin());
    }

    // Now go through the list of removals and remove them from the map, and
    // from other connections
    for (const auto &removal : to_remove) {
      lights.erase(removal);
    }

    // Now remove "removals" from connections of remaining nodes
    for (auto &[light_id, neighbours] : lights) {
      std::erase_if(neighbours, [&](const std::string &neighbour) {
        return to_remove.contains(neighbour);
      });
    }
  }

  const auto &[remaining_light, _] = *lights.begin();
  std::println(stdout, "Day 6 :: Part 1: {}", remaining_light);
}

std::vector<std::vector<std::string>>
build_grid(std::unordered_map<std::string, std::vector<std::string>> &lights,
           const std::string &corner_id, const std::string &flip_axis) {
  int num_lights = lights.size();
  // Set of what lights we've already placed on the grid
  std::set<std::string> placed;
  // The size of the edge of a grid (square root of total number of lights)
  int edge_size = std::sqrt(num_lights);

  // Initialise a grid of exactly the right size
  std::vector<std::vector<std::string>> grid(
      edge_size, std::vector<std::string>(edge_size, ""));

  // Place the corner at x,y: 0,0
  placed.insert(corner_id);
  grid[0][0] = corner_id;

  // Place the next connection at x,y: 0,1
  placed.insert(lights[corner_id][0]);
  grid[0][1] = lights[corner_id][0];

  // Build up the top row on the x-axis
  for (int x{2}; x < edge_size; ++x) {
    std::string previous_light_id = grid[0][x - 1];
    std::vector<std::string> neighbours = lights[previous_light_id];
    for (std::string neighbour : neighbours) {
      if (lights[neighbour].size() != 4 && !placed.contains(neighbour)) {
        placed.insert(neighbour);
        grid[0][x] = neighbour;
      }
    }
  }

  // Build the remaining rows and columns
  for (int y{1}; y < edge_size; ++y) {
    for (int x{0}; x < edge_size; ++x) {
      std::string neighbour_above = grid[y - 1][x];
      std::vector<std::string> options = lights[neighbour_above];
      for (std::string neighbour : options) {
        if (!placed.contains(neighbour)) {
          placed.insert(neighbour);
          grid[y][x] = neighbour;
        }
      }
    }
  }

  // Flip on the y or x axis if specified
  if (flip_axis == "y") {
    std::vector<std::vector<std::string>> flipped_grid(
        edge_size, std::vector<std::string>(edge_size, ""));
    for (int x{0}; x < edge_size; ++x) {
      for (int y{0}; y < edge_size; ++y) {
        std::string value = grid[y][x];
        flipped_grid[y][x * -1 + (edge_size - 1)] = value;
      }
    }
    return flipped_grid;
  } else if (flip_axis == "x") {
    std::vector<std::vector<std::string>> flipped_grid(
        edge_size, std::vector<std::string>(edge_size, ""));
    for (int x{0}; x < edge_size; ++x) {
      for (int y{0}; y < edge_size; ++y) {
        std::string value = grid[y][x];
        flipped_grid[y * -1 + (edge_size - 1)][x] = value;
      }
    }
    return flipped_grid;
  }

  return grid;
}

void day6::solve_part2(const std::vector<std::string> &input) {
  // Map of all lights and their connections
  std::unordered_map<std::string, std::vector<std::string>> lights;

  // Build the map of lights
  for (std::string line : input) {
    std::vector<std::string> parts = utils::split_on(line, '-');
    std::string light_id = parts[0];
    for (std::string neighbour : utils::split_on(parts[1], ',')) {
      lights[light_id].push_back(neighbour);
      lights[neighbour].push_back(light_id);
    }
  }

  /*
   * Strategy:
   *   Given we now have a map of all lights and their neighbours, we can find
   * all 4 corners of the grid. Once that is found, we can then build the grid
   * using the number of neighbours as a hint towards whether it is a corner,
   * edge or middle light, building up our top row of light IDs before moving
   * down into the middle row by row.
   *
   *   We then build a function (build_grid(), in this case) which takes a
   * corner point as an origin, and assigns coordinates to all lights on the
   * grid as though that corner peice was 0,0.
   *
   *   We can also specify whether to flip the grid about the y or x axis, which
   * (in the example of the y axis), takes the x coordinate of a light and makes
   * it negative (* -1) then shifts the grid "right" by the width of the grid.
   * Meaning a light on a 20 x 20 grid at x = 5 would first become x = -5, then
   * we would shift by 20 to the "right", making it x = 15 - which is equivalent
   * to flipping the grid on the y axis.
   *
   *   We can also do the same on the x axis by changing the y coordinate in the
   * same way.
   *
   *   We then simply have to loop over all four rotations, and for each,
   * produce a grid with no flip, y flip and x flip, and for each of those
   * grids:
   *
   *   * Move the light with ID 1 to where the puzzle input specifies it should
   * be
   *   * Find the amount we had to shift by, and apply that to the lights with
   * ID 2 and 3
   *   * If all three lights match up with their required coordinates, shift the
   * coordinates of ID 2026 by the same amount and return those coordinates.
   * */

  bool solved{false};
  std::vector<std::string> corner_ids;
  for (const auto &[light_id, _] : lights)
    if (lights[light_id].size() == 2)
      corner_ids.push_back(light_id);

  std::pair<int, int> final_tt6_coords;

  while (!solved) {
    std::vector<std::string> flips{"n", "y", "x"}; // n = none

    for (std::string corner_id : corner_ids) {
      std::println(stdout, "Using corner: {}", corner_id);
      for (std::string flip_axis : flips) {
        std::println(stdout, "Using flip: {}", flip_axis);
        auto grid = build_grid(lights, corner_id, flip_axis);
        int grid_size = grid.size();

        std::pair<int, int> req_one_coords{47, 30};
        std::pair<int, int> req_two_coords{29, 59};
        std::pair<int, int> req_three_coords{56, 35};
        std::pair<int, int> one_coords;
        std::pair<int, int> two_coords;
        std::pair<int, int> three_coords;
        std::pair<int, int> tt6_coords;

        for (int x{0}; x < grid_size; ++x) {
          for (int y{0}; y < grid_size; ++y) {
            if (grid[y][x] == "1")
              one_coords = {x, y};
            else if (grid[y][x] == "2")
              two_coords = {x, y};
            else if (grid[y][x] == "3")
              three_coords = {x, y};
            else if (grid[y][x] == "2026")
              tt6_coords = {x, y};
            else
              continue;
          }
        }

        std::pair<int, int> diff_to_req = {
            req_one_coords.first - one_coords.first,
            req_one_coords.second - one_coords.second};
        std::pair<int, int> moved_one = {one_coords.first + diff_to_req.first,
                                         one_coords.second +
                                             diff_to_req.second};
        std::pair<int, int> moved_two = {two_coords.first + diff_to_req.first,
                                         two_coords.second +
                                             diff_to_req.second};
        std::pair<int, int> moved_three = {
            three_coords.first + diff_to_req.first,
            three_coords.second + diff_to_req.second};
        std::pair<int, int> moved_tt6 = {tt6_coords.first + diff_to_req.first,
                                         tt6_coords.second +
                                             diff_to_req.second};

        std::println(stdout, "Initial values:");
        std::println(stdout, "1: {}\n2: {}\n3: {}\n2026: {}", one_coords,
                     two_coords, three_coords, tt6_coords);
        std::println(stdout, "Diffs in values:");
        std::println(stdout, "{}", diff_to_req);
        std::println(stdout, "Transformed values / required values:");
        std::println(stdout,
                     "1: {}/{}\n2: {}/{}\n3: {}/{}\n2026: "
                     "{}\n----------------------------------\n",
                     moved_one, req_one_coords, moved_two, req_two_coords,
                     moved_three, req_three_coords, moved_tt6);

        if (moved_one == req_one_coords && moved_two == req_two_coords &&
            moved_three == req_three_coords) {
          solved = true;
          final_tt6_coords = moved_tt6;
          break;
        }
      }
      if (solved)
        break;
    }
  }

  std::println(stdout, "Day 6 :: Part 2: {}", final_tt6_coords);
}
