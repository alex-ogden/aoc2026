#include "day5.hpp"
#include <algorithm>
#include <print>
#include <queue>
#include <set>
#include <string>

const std::filesystem::path filepath = "inputs/day5/input.txt";

std::string get_button_value(std::string &button) {
  return utils::strip_char(utils::strip_char(button, '['), ']');
}

int get_octal_rep(int value) {
  int result{0};
  int place{1};

  while (value != 0) {
    result += (value % 8) * place;
    value /= 8;
    place *= 10;
  }
  return result;
}

void run_button_presses(int value, std::set<int> &numbers,
                        std::vector<std::string> &buttons,
                        int presses_remaining) {
  if (presses_remaining == 0)
    return;

  // Keeps terminal output tidy, one tab per level of button pressing
  std::string output_tabs(3 - presses_remaining, '\t');

  for (std::string button : buttons) {
    int local_presses_remaining = presses_remaining;
    int local_value = value;
    std::string button_value = get_button_value(button);

    if (button_value.contains('/')) {
      local_value = local_value / std::stoi(button_value.erase(0, 1));
    } else if (button_value.contains('*')) {
      local_value = local_value * std::stoi(button_value.erase(0, 1));
    } else if (button_value.contains('>')) {
      char target = button_value[0];
      char replacement = button_value[3];
      std::string string_local_value = std::to_string(local_value);
      std::replace(string_local_value.begin(), string_local_value.end(), target,
                   replacement);
      local_value = std::stoi(string_local_value);
    } else if (button_value == "oct") {
      local_value = get_octal_rep(local_value);
    } else if (button_value == "bksp") {
      if (std::to_string(local_value).length() == 1) {
        local_value = 0;
      } else {
        std::string string_local_value = std::to_string(local_value);
        string_local_value.pop_back();
        local_value = std::stoi(string_local_value);
      }
    } else {
      // It's just a number, add the local_value
      if (local_value == 0)
        local_value = std::stoi(button_value);
      else
        local_value = std::stoi(std::to_string(local_value) + button_value);
    }

    // Add to set and reset local_value
    numbers.insert(local_value);

    // If we're out of presses, return, if not find permuations of
    // all presses from this point
    local_presses_remaining--;
    run_button_presses(local_value, numbers, buttons, local_presses_remaining);
  }
}

int press_button(int input, std::string &button) {
  int value = input;
  std::string button_value = get_button_value(button);

  if (button_value.contains('/')) {
    value = value / std::stoi(button_value.erase(0, 1));
  } else if (button_value.contains('*')) {
    value = value * std::stoi(button_value.erase(0, 1));
  } else if (button_value.contains('>')) {
    char target = button_value[0];
    char replacement = button_value[3];
    std::string string_value = std::to_string(value);
    std::replace(string_value.begin(), string_value.end(), target, replacement);
    value = std::stoi(string_value);
  } else if (button_value == "oct") {
    value = get_octal_rep(value);
  } else if (button_value == "bksp") {
    if (std::to_string(value).length() == 1) {
      value = 0;
    } else {
      std::string string_value = std::to_string(value);
      string_value.pop_back();
      value = std::stoi(string_value);
    }
  } else {
    // It's just a number, add the value
    if (value == 0)
      value = std::stoi(button_value);
    else
      value = std::stoi(std::to_string(value) + button_value);
  }

  return value;
}

int day5::part1() {
  auto input = utils::read_file(filepath);
  solve_part1(input);
  return 0;
}

int day5::part2() {
  auto input = utils::read_file(filepath);
  solve_part2(input);
  return 0;
}

void day5::solve_part1(const std::string &input) {
  std::vector<std::string> buttons = utils::split_on(input, ' ');
  std::set<int> numbers; // Holds all numbers that can be created

  int value{0};
  numbers.insert(value);
  int presses_remaining{3};
  run_button_presses(value, numbers, buttons, presses_remaining);

  // Now add up all the numbers
  int total{0};
  for (int num : numbers)
    total += num;

  std::println(stdout, "Day 5 :: Part 1: {}", total);
}

// I believe this is what they call breadth-first-search (???)
void day5::solve_part2(const std::string &input) {
  std::vector<std::string> buttons = utils::split_on(input, ' ');

  // Create a set of numbers that we've seen before
  std::set<int> numbers;
  // Create a queue of numbers to check button presses on
  std::queue<int> queue;

  // Start by adding 0 (initial value) in both the queue and the seen-numbers
  numbers.insert(0);
  queue.push(0);

  // Whilst we still have numebers to check, check them against each button
  // press
  while (!queue.empty()) {
    // Get number from the front of the queue
    int number = queue.front();
    queue.pop();
    // Try each button aganinst that number
    for (std::string button : buttons) {
      int new_number = press_button(number, button);

      // If the new result is > 4 digits, skip it and move onto next button
      if (new_number >= 10000)
        continue;

      // Otherwise, add the number to the queue if it's a number we've not
      // seen before
      if (numbers.insert(new_number).second)
        queue.push(new_number);
    }
  }

  // When the queue is empty, we should total up the numbers
  int total{0};
  for (int num : numbers)
    total += num;

  std::println(stdout, "Day 5 :: Part 2: {}", total);
}
