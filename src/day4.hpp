#include "utils.hpp"

namespace day4 {
// Helper functions
int bruteforce(const std::string &barcode,
               const std::unordered_set<char> &colours);

int part1();
int part2();
void solve_part1(std::vector<std::string> &barcodes);
void solve_part2(const std::string &big_barcode);
} // namespace day4
