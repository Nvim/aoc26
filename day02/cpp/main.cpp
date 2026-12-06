#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>

// clang-format off
static std::string waypoints = "roygbv";
static constexpr size_t distances[6][6] = {
    {6, 1, 2, 3, 4, 5},
    {5, 6, 1, 2, 3, 4},
    {4, 5, 6, 1, 2, 3},
    {3, 4, 5, 6, 1, 2},
    {2, 3, 4, 5, 6, 1},
    {1, 2, 3, 4, 5, 6},
  };
// clang-format on

size_t part_1(std::string& program) {
  std::istringstream iss{program};
  char next_instruction;
  size_t ret = 0;
  size_t idx = 0;

  while (true) {
    iss >> next_instruction;
    if (iss.bad() || iss.eof()) {
      break;
    }

    int next_idx = waypoints.find(next_instruction);
    ret += distances[idx][next_idx];
    idx = next_idx;
  }

  return ret;
}

int main() {
  auto f = std::ifstream{"input.txt"};
  std::string line;
  if (!std::getline(f, line)) {
    return 1;
  }

  std::cout << "part 1: " << part_1(line) << std::endl;
}
