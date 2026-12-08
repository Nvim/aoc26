#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>

int process_line(const std::string &line) {
  int len = line.size();

  int chunk_sz = 1;
  for (; chunk_sz < len; chunk_sz++) {

    std::string pattern = line.substr(0, chunk_sz);
    int i = 0;
    for (; i < len; i++) {
      if (line[i] == '?') {
        continue;
      }

      if (pattern[i % chunk_sz] == '?') {
        pattern[i % chunk_sz] = line[i];
        continue;
      }
      if (line[i] != pattern[i % chunk_sz]) {
        break;
      }
    }

    if (i == len) {
      break;
    }
  }

  return chunk_sz;
}

std::string read_file_no_newline(std::ifstream &stream, size_t size);

int main() {

  static constexpr const char *filepath{"input.txt"};

  const auto part1 = []() {
    auto f = std::ifstream{filepath};
    std::string line;

    int count{0};
    while (std::getline(f, line)) {
      count += process_line(line);
    }

    std::cout << "part 1: " << count << "\n";
  };

  const auto part2 = []() {
    auto f2 = std::ifstream{filepath};
    auto big_line =
        read_file_no_newline(f2, std::filesystem::file_size(filepath));
    auto count = process_line(big_line);
    std::cout << "part 2: " << count << "\n";
  };

  part1();
  part2();

  return 0;
}

std::string read_file_no_newline(std::ifstream &stream, size_t size) {
  std::string ret(size, '\0');
  stream.read(ret.data(), size);

  ret.erase(std::remove(ret.begin(), ret.end(), '\n'), ret.end());

  return ret;
}
