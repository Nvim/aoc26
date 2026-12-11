#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <unordered_set>

int part_1(std::ifstream &f) {

  std::string line;
  std::unordered_map<int, std::unordered_set<int>> graph{};

  while (std::getline(f, line)) {
    std::stringstream ss{line};
    int key;
    char sep;

    ss >> key;
    ss >> sep;

    auto &v = graph[key];
    while (ss.good() && !ss.eof()) {
      int value;
      ss >> value;
      ss >> sep;
      v.insert(value);

      // bidirectional:
      auto &other = graph[value];
      other.insert(key);
    }
  }

  while (true) {
    int ret;
    std::unordered_set<int> removals{};
    for (auto it = graph.begin(); it != graph.end(); ++it) {
      auto &[key, set] = *it;
      if (set.size() < 4) {
        removals.insert(key);
        ret = key;
      }
    }

    if (removals.size() == 1) {
      return ret;
    }

    for (const auto &key : removals) {
      auto &set = graph[key];
      for (auto other_key : set) {
        std::unordered_set<int> &other_set = graph[other_key];
        other_set.erase(key);
      }

      graph.erase(key);
    }
  }

  return -1;
}

int main() {
  auto f = std::ifstream{"input.txt"};

  std::cout << "part 1: " << part_1(f) << "\n";

  return 0;
}
