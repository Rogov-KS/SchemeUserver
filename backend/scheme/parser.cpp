#include "parser.hpp"

#include <cstddef>
#include <exception>
#include <stdexcept>
#include <string>

namespace scheme {

double ParseNumber(const std::string& token) {
  std::size_t parsed_size = 0;
  const double value = std::stod(token, &parsed_size);
  if (parsed_size != token.size()) {
    throw std::runtime_error("expected number, got '" + token + "'");
  }
  return value;
}

bool IsNumberToken(const std::string& token) {
  if (token.empty()) {
    return false;
  }
  std::size_t parsed_size = 0;
  try {
    std::stod(token, &parsed_size);
  } catch (const std::exception&) {
    return false;
  }
  return parsed_size == token.size();
}

Expr ReadExpr(const std::vector<std::string>& tokens, std::size_t& position) {
  if (position >= tokens.size()) {
    throw std::runtime_error("unexpected end of input");
  }
  if (tokens[position] == "(") {
    ++position;
    Expr list;
    while (position < tokens.size() && tokens[position] != ")") {
      list.list.push_back(ReadExpr(tokens, position));
    }
    if (position >= tokens.size() || tokens[position] != ")") {
      throw std::runtime_error("missing ')'");
    }
    ++position;
    return list;
  }
  if (tokens[position] == ")") {
    throw std::runtime_error("unexpected ')'");
  }
  Expr atom;
  atom.atom = tokens[position++];
  return atom;
}

}  // namespace scheme
