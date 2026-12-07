// #include <fstream>
#include <iostream>

int get_min_repeats(const std::string &line) {
  int ret{1};

  int len = line.size();
  int i{0};

  while (i < ret && ret < len) {
    if (line[i] != line[i + ret]) {
      ret++;
      i = 0;
    } else {
      i++;
    }
  }

  return ret;
}

int main() {
  auto test = [](const std::string &line, int expect) {
    auto got = get_min_repeats(line);
    if (expect == got) {
      std::cout << "[PASS]: " << line << " => " << expect << "\n";
    } else {
      std::cout << "[FAIL]: " << line << " => " << got << "(wanted " << expect
                << ")\n";
    }
  };

  struct testcase {
    std::string str;
    int expect;
  };

  // clang-format off
  testcase lines[] = {
    {"rgbrgbrgbr", 3},
    {"rv", 2},
    {"ovyvo", 5},
    {"ovyvoovyvoovyvo", 5},
    {"bvbg", 4},
    {"bvbgbvbg", 4},
    {"bbbbbbb", 1},
    {"abayzabayz", 5},
  };
  // clang-format on

  for (const auto &line : lines) {
    test(line.str, line.expect);
  }

  // auto f = std::ifstream{"input.txt"};
  // std::string line;
  // while (std::getline(f, line)) {
  //   std::cout << line << " -> " << get_min_repeats(line) << "\n";
  // }

  return 0;
}
