#include <array>
#include <cassert>
#include <fstream>
#include <iostream>
#include <optional>
#include <vector>

enum Connector {
  LEFT_DOWN = '7',
  RIGHT_DOWN = 'F',
  LEFT_UP = 'J',
  RIGHT_UP = 'L',
  VERTICAL = '|',
  HORIZONTAL = '-',
  BLOCK = '#',
  UNKNOWN = '.'
};

static constexpr int connector_duration(Connector c) {
  switch (c) {
  case LEFT_DOWN:
    return 7;
  case RIGHT_DOWN:
    return 5;
  case LEFT_UP:
    return 13;
  case RIGHT_UP:
    return 11;
  case VERTICAL:
    return 2;
  case HORIZONTAL:
    return 3;
  default:
    return 0;
  }
  return 0;
}

struct Grid {

  explicit Grid(std::ifstream &f) {
    std::string line;
    while (std::getline(f, line)) {
      _grid.push_back(line);
    }
    _size = _grid.size();
  }

  std::optional<Connector> get(size_t x, size_t y) const {
    if (x < 0 || y < 0 || x >= _grid[0].size() || y >= _grid.size()) {
      return {};
    }
    return char_to_conn(_grid[y][x]);
  }

  void set(size_t x, size_t y, Connector value) { _grid[y][x] = value; }

  void print() const {
    for (const auto &l : _grid) {
      std::cout << l << "\n";
    }
  }

  size_t get_print_time() const {
    size_t ret = 0;
    for (size_t y = 0; y < _size; y++) {
      for (size_t x = 0; x < _size; x++) {
        auto time = connector_duration(get(x, y).value_or(UNKNOWN));
        auto factor = y + 1 + (x * 1000);
        time *= factor;
        ret += time;
      }
    }
    return ret;
  }

  Connector char_to_conn(char c) const {
    switch (c) {
    case '7':
      return LEFT_DOWN;
    case 'F':
      return RIGHT_DOWN;
    case 'J':
      return LEFT_UP;
    case 'L':
      return RIGHT_UP;
    case '|':
      return VERTICAL;
    case '-':
      return HORIZONTAL;
    case '#':
      return BLOCK;
    case '.':
      return UNKNOWN;
    }
    assert(false);
    return UNKNOWN;
  }

  size_t _size;
  std::vector<std::string> _grid;
};

std::optional<Connector> try_connect(Grid &grid, int x, int y) {
  auto cur = grid.get(x, y);
  if (!cur.has_value() || cur != UNKNOWN) {
    return {};
  }
  auto right = grid.get(x + 1, y).value_or(BLOCK);
  auto left = grid.get(x - 1, y).value_or(BLOCK);
  auto top = grid.get(x, y - 1).value_or(BLOCK);
  auto down = grid.get(x, y + 1).value_or(BLOCK);

  // clang-format off
  static constexpr auto must_right = std::array{HORIZONTAL, LEFT_DOWN, LEFT_UP};
  static constexpr auto must_left  = std::array{HORIZONTAL, RIGHT_DOWN, RIGHT_UP};
  static constexpr auto must_down  = std::array{VERTICAL, LEFT_UP, RIGHT_UP};
  static constexpr auto must_up    = std::array{VERTICAL, LEFT_DOWN, RIGHT_DOWN};
  // clang-format on

  auto r = std::ranges::find(must_right, right) != must_right.end();
  auto l = std::ranges::find(must_left, left) != must_left.end();
  auto u = std::ranges::find(must_up, top) != must_up.end();
  auto d = std::ranges::find(must_down, down) != must_down.end();

  // clang-format off
  if (r && l) { return HORIZONTAL; }
  if (u && d) { return VERTICAL; }
  if (r && u) { return RIGHT_UP; }
  if (r && d) { return RIGHT_DOWN; }
  if (l && u) { return LEFT_UP; }
  if (l && d) { return LEFT_DOWN; }

  r |= right == '.';
  l |= left == '.';
  u |= top == '.';
  d |= down == '.';

  int can = 0;
  if(r) can++;
  if(l) can++;
  if(u) can++;
  if(d) can++;
  if (can != 2) { return {}; }

  if (r && l) { return HORIZONTAL; }
  if (u && d) { return VERTICAL; }
  if (r && u) { return RIGHT_UP; }
  if (r && d) { return RIGHT_DOWN; }
  if (l && u) { return LEFT_UP; }
  if (l && d) { return LEFT_DOWN; }
  // clang-format on

  return {};
}

int main() {
  auto f = std::ifstream{"input.txt"};
  if (f.bad() || f.eof() || !f.is_open()) {
    return 1;
  }

  Grid grid{f};

  const auto loops = [&]() -> bool {
    for (size_t y = 0; y < grid._size; y++) {
      for (size_t x = 0; x < grid._size; x++) {
        auto ret = try_connect(grid, x, y);
        if (ret.has_value()) {
          grid.set(x, y, ret.value());
          return true;
        }
      }
    }
    return false;
  };

  while (loops() == true) {
  }

  size_t print_time = grid.get_print_time();
  std::cout << "time: " << print_time << "\n";

  return 0;
}
