#include <fstream>
#include <iostream>
#include <vector>

size_t part_1(std::vector<std::string>& lines) {
  auto height = lines.size();

  size_t count = 0;
  for (size_t i = 0; i < height - 1; i++) {
    for (size_t j = 0; j < height - 1; j++) {
      if (lines[i][j] != '#') {
        continue;
      }
      auto max = std::max(i, j);
      for (size_t inc = 1; inc < (height - max); inc++) {
        if (lines[i][j + inc] == '#' && lines[i + inc][j] == '#' &&
            lines[i + inc][j + inc] == '#') {
          count++;
        }
      }
    }
  }
  return count;
}

int main() {
  auto f = std::ifstream{"input.txt"};
  std::vector<std::string> lines;
  std::string line;
  while (std::getline(f, line)) {
    lines.push_back(line);
  }

  std::cout << "part 1: " << part_1(lines) << "\n";
}
