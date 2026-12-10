#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_set>
#include <vector>

enum class TokenKind {
  NUMBER,
  MULTIPLY,
  DIVIDE,
  REPLACE,
  OCTAL,
  BKSP,

  INVALID,
};

struct Token {
  TokenKind kind;
  int arg1;
  int arg2;
};

TokenKind wordToTokenKind(std::string &word) {
  // clang-format off
  if (word == "oct") {return TokenKind::OCTAL; }
  else if (word == "bksp") {return TokenKind::BKSP; }
  else if (word[0] == '-' && word[1] == '>') { return TokenKind::REPLACE; }
  else if (word[0] == '/') {return TokenKind::DIVIDE; }
  else if (word[0] == '*') {return TokenKind::MULTIPLY; }
  // clang-format on
  assert(false);
  return TokenKind::INVALID;
}

std::string print_kind(TokenKind k) {
  switch (k) {
  case TokenKind::NUMBER:
    return "NUMBER";
  case TokenKind::MULTIPLY:
    return "MULTIPLY";
  case TokenKind::DIVIDE:
    return "DIVIDE";
  case TokenKind::REPLACE:
    return "REPLACE";
  case TokenKind::OCTAL:
    return "OCTAL";
  case TokenKind::BKSP:
    return "BKSP";
  case TokenKind::INVALID:
    return "INVALID";
  }
}

int do_replace(int ret, int arg1, int arg2) {
  std::string str = std::to_string(ret);
  std::string src = std::to_string(arg1);
  std::string dst = std::to_string(arg2);
  size_t pos = 0;
  while ((pos = str.find(src, pos)) != std::string::npos) {
    str.replace(pos, src.length(), dst);
    pos += dst.length();
  }
  return std::stoi(str);
}

int do_oct(int n) {
  int octal = 0;
  int place = 1;

  while (n > 0) {
    int remainder = n % 8;
    octal += remainder * place;
    n /= 8;
    place *= 10;
  }

  return octal;
}

std::vector<Token> tokenize(std::string &line) {
  std::stringstream ss{line};
  std::string str;
  std::vector<Token> ret{};
  while (ss >> str) {

    // strip braces
    str = str.substr(1, str.length() - 2);

    std::stringstream token_stream{str};

    int first_arg{0};

    if (std::isdigit(str[0])) {
      token_stream >> first_arg;
    }
    if (token_stream.eof()) {
      ret.push_back({TokenKind::NUMBER, first_arg, 0});
      continue;
    }

    std::string word{};
    char c;
    while (token_stream.get(c)) {
      if (std::isdigit(c)) {
        token_stream.unget();
        break;
      }
      word += c;
    }

    TokenKind kind = wordToTokenKind(word);
    Token token{kind, first_arg, 0};

    if (kind == TokenKind::REPLACE) {
      token_stream >> token.arg2;
    }

    if (kind == TokenKind::MULTIPLY || kind == TokenKind::DIVIDE) {
      token_stream >> token.arg1;
    }

    ret.push_back(token);
  }

  return ret;
}

int do_token(const Token &token, int ret) {
  switch (token.kind) {
  case TokenKind::NUMBER:
    return ret * 10 + token.arg1;
  case TokenKind::MULTIPLY:
    return ret * token.arg1;
  case TokenKind::DIVIDE:
    return ret / token.arg1;
  case TokenKind::REPLACE:
    return do_replace(ret, token.arg1, token.arg2);
  case TokenKind::OCTAL:
    return do_oct(ret);
  case TokenKind::BKSP:
    return ret / 10;
  case TokenKind::INVALID:
    break;
  }
  return -1;
}

bool try_combinations(const std::vector<Token> &tokens,
                      std::unordered_set<int> &rets) {
  std::unordered_set<int> adds{};
  for (auto a : rets) {
    for (const auto &token : tokens) {
      int ret = do_token(token, a);

      if(ret < 10000) {
        adds.insert(ret);
      }
    }
  }

  auto before = rets.size();
  rets.insert(adds.begin(), adds.end());
  auto after = rets.size();

  return after - before > 0;
}

int main() {
  auto f = std::ifstream{"input.txt"};
  std::string line;

  if (!std::getline(f, line)) {
    return 1;
  }

  auto tokens = tokenize(line);

  const auto part_1 = [&tokens]() {
    std::unordered_set<int> rets{};
    rets.insert(0);

    try_combinations(tokens, rets);
    try_combinations(tokens, rets);
    try_combinations(tokens, rets);

    int real_ret{0};
    for (auto a : rets) {
      real_ret += a;
    }
    return real_ret;
  };

  const auto part_2 = [&tokens]() {
    std::unordered_set<int> rets{};
    rets.insert(0);

    while (try_combinations(tokens, rets) == true) {}

    int real_ret{0};
    for (auto a : rets) {
      real_ret += a;
    }
    return real_ret;
  };

  std::cout << "part 1: " << part_1() << std::endl;
  std::cout << "part 2: " << part_2() << std::endl;

  return 0;
}
