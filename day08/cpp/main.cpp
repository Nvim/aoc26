#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>

int main() {
  auto f = std::ifstream{"input.txt"};

  std::string line;

  std::uint64_t length{0};
  std::uint64_t start{0};
  std::string seed;

  std::string word;

  f >> word;
  f >> seed;

  f >> word;
  f >> word;
  f >> start;

  f >> word;
  f >> word;
  f >> length;

  std::cout << "Seed: " << seed << "\n";
  std::cout << "Start: " << start << "\n";
  std::cout << "Length: " << length << "\n";

  int step = 1;
  while (seed.length() < length + start) {
    std::string suffix{""};
    for (int i = step * 2 - 2; i >= step - 1; i--) {
      suffix += seed[i];
    }
    seed += suffix;
    step++;
  }

  std::string_view ret{seed.data() + start-1, length};
  std::cout << "part 1: " << ret << "\n";

  return 0;
}
