#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <vector>

int sort_and_mul(std::vector<std::pair<int, int>> &pairs,
                           bool reverse) {
  if (reverse) {
    std::partial_sort(pairs.begin(), pairs.begin() + 3, pairs.end(),
                      [](auto &a, auto &b) { return a.second < b.second; });
  } else {
    std::partial_sort(pairs.begin(), pairs.begin() + 3, pairs.end(),
                      [](auto &a, auto &b) { return a.second > b.second; });
  }
  return pairs[0].first * pairs[1].first * pairs[2].first;
}

int main() {
  auto f = std::ifstream{"input.txt"};

  std::string line;
  std::unordered_map<int, int> freqs{};

  while (std::getline(f, line)) {
    int n;
    std::istringstream iss{line};
    iss >> n;

    freqs[n]++;
  }

  std::vector<std::pair<int, int>> pairs{};
  pairs.reserve(freqs.size());

  for (auto &pair : freqs) {
    pairs.push_back(pair);
  }
  std::cout << "part 1: " << sort_and_mul(pairs, false) << "\n";
  std::cout << "part 2: " << sort_and_mul(pairs, true) << "\n";
}
