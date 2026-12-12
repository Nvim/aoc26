#include <cassert>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <unordered_map>

struct Line {
  virtual std::pair<int, int> resolve() const = 0;
  virtual ~Line() = default;
};

std::unordered_map<std::string, std::unique_ptr<Line>> lines{};

struct Exact : Line {
  int x;
  int y;

  Exact(int X, int Y) : x{X}, y{Y} {}
  std::pair<int, int> resolve() const override {
    return {x, y};
  };
};

struct OffsetFrom : Line {
  int x;
  int y;
  std::string parent;

  OffsetFrom(int X, int Y, std::string par) : x{X}, y{Y}, parent{par} {};

  std::pair<int, int> resolve() const override {
    auto it = lines.find(parent);
    auto parent_pos = it->second->resolve();

    std::pair<int, int> ret = {parent_pos.first + x, parent_pos.second + y};
    return ret;
  };
};

struct Between : Line {
  std::string parent1;
  std::string parent2;

  Between(std::string par1, std::string par2) : parent1{par1}, parent2{par2} {};

  std::pair<int, int> resolve() const override {
    auto it = lines.find(parent1);
    auto [x1, y1] = it->second->resolve();

    auto it2 = lines.find(parent2);
    auto [x2, y2] = it2->second->resolve();

    std::pair<int, int> ret{};
    if (x1 > x2) {
      auto dist = x1 - x2;
      ret.first = x2 + (dist / 2);
    } else {
      auto dist = x2 - x1;
      ret.first = x1 + (dist / 2);
    }
    if (y1 > y2) {
      auto dist = y1 - y2;
      ret.second = y2 + (dist / 2);
    } else {
      auto dist = y2 - y1;
      ret.second = y1 + (dist / 2);
    }
    return ret;
  }
};

int main() {
  auto f = std::ifstream{"input.txt"};

  std::string line;

  while (std::getline(f, line)) {
    std::stringstream ss{line};
    std::string name;
    std::string s_tmp;
    char c_tmp;

    ss >> name;
    ss >> s_tmp;

    assert(ss.get() == ' ');

    char got = ss.get();
    if (got == 'a') {
      ss.get(); // t
      int x, y;
      ss >> x;
      ss >> c_tmp; // ,
      ss >> y;

      auto n = std::make_unique<Exact>(x, y);
      lines.insert({name, std::move(n)});
    } else if (got == 'b') {
      ss >> s_tmp; // etween
      std::string parent1, parent2;

      ss >> parent1;
      ss >> s_tmp; // and
      ss >> parent2;

      auto n = std::make_unique<Between>(parent1, parent2);
      lines.insert({name, std::move(n)});
    } else {
      ss.unget();
      int x, y;
      std::string parent;

      ss >> x;
      ss >> c_tmp; // ,
      ss >> y;

      ss >> s_tmp; // from
      ss >> parent;

      auto n = std::make_unique<OffsetFrom>(x, y, parent);
      lines.insert({name, std::move(n)});
    }
  }

  auto it = lines.find("SHOVEL");
  assert(it != lines.end());
  auto ret = it->second->resolve();
  std::cout << "part 1: " << ret.first << ", " << ret.second << "\n";

  return 0;
}
