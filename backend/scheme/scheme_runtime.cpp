#include "scheme_runtime.hpp"

#include <cmath>
#include <cctype>
#include <cstddef>
#include <exception>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace scheme {
namespace {

std::vector<std::string> Tokenize(std::string_view input) {
  std::vector<std::string> tokens;
  std::string current;

  for (const char ch : input) {
    if (ch == '(' || ch == ')') {
      if (!current.empty()) {
        tokens.push_back(current);
        current.clear();
      }
      tokens.emplace_back(1, ch);
      continue;
    }

    if (std::isspace(static_cast<unsigned char>(ch))) {
      if (!current.empty()) {
        tokens.push_back(current);
        current.clear();
      }
      continue;
    }

    current.push_back(ch);
  }

  if (!current.empty()) {
    tokens.push_back(current);
  }

  return tokens;
}

double ParseNumber(const std::string& token) {
  std::size_t parsed_size = 0;
  const double value = std::stod(token, &parsed_size);
  if (parsed_size != token.size()) {
    throw std::runtime_error("expected number, got '" + token + "'");
  }
  return value;
}

std::string FormatNumber(double value) {
  const double rounded = std::round(value);
  if (std::fabs(value - rounded) < 1e-12) {
    return std::to_string(static_cast<long long>(rounded));
  }

  std::ostringstream out;
  out.precision(12);
  out << std::fixed << value;
  std::string text = out.str();
  while (!text.empty() && text.back() == '0') {
    text.pop_back();
  }
  if (!text.empty() && text.back() == '.') {
    text.pop_back();
  }
  return text;
}

class Parser final {
 public:
  explicit Parser(std::vector<std::string> tokens) : tokens_(std::move(tokens)) {}

  double ParseProgram() {
    if (tokens_.empty()) {
      throw std::runtime_error("empty expression");
    }

    const double result = ParseExpr();
    if (position_ != tokens_.size()) {
      throw std::runtime_error("unexpected token '" + tokens_[position_] + "'");
    }
    return result;
  }

 private:
  double ParseExpr() {
    EnsureHasToken("unexpected end of expression");
    const std::string& token = tokens_[position_];
    if (token == "(") {
      ++position_;
      return ParseList();
    }
    if (token == ")") {
      throw std::runtime_error("unexpected ')'");
    }
    ++position_;
    return ParseNumber(token);
  }

  double ParseList() {
    EnsureHasToken("expected operator after '('");
    const std::string op = tokens_[position_++];
    if (op == "(" || op == ")") {
      throw std::runtime_error("expected operator symbol");
    }

    std::vector<double> args;
    while (true) {
      EnsureHasToken("missing ')'");
      if (tokens_[position_] == ")") {
        ++position_;
        break;
      }
      args.push_back(ParseExpr());
    }

    if (op == "+") {
      double sum = 0.0;
      for (const double value : args) sum += value;
      return sum;
    }

    if (op == "*") {
      double product = 1.0;
      for (const double value : args) product *= value;
      return product;
    }

    if (op == "-") {
      if (args.empty()) throw std::runtime_error("'-' expects at least one argument");
      if (args.size() == 1) return -args.front();
      double result = args.front();
      for (std::size_t i = 1; i < args.size(); ++i) result -= args[i];
      return result;
    }

    if (op == "/") {
      if (args.empty()) throw std::runtime_error("'/' expects at least one argument");
      if (args.size() == 1) {
        if (std::fabs(args.front()) < 1e-12) throw std::runtime_error("division by zero");
        return 1.0 / args.front();
      }

      double result = args.front();
      for (std::size_t i = 1; i < args.size(); ++i) {
        if (std::fabs(args[i]) < 1e-12) throw std::runtime_error("division by zero");
        result /= args[i];
      }
      return result;
    }

    throw std::runtime_error("unsupported operator '" + op + "'");
  }

  void EnsureHasToken(const std::string& message) const {
    if (position_ >= tokens_.size()) {
      throw std::runtime_error(message);
    }
  }

  std::vector<std::string> tokens_;
  std::size_t position_{0};
};

}  // namespace

SchemeRuntime::EvalResult SchemeRuntime::Evaluate(std::string_view expression) const {
  try {
    const auto tokens = Tokenize(expression);
    Parser parser(tokens);
    const double value = parser.ParseProgram();

    EvalResult result;
    result.ok = true;
    result.output = FormatNumber(value);
    return result;
  } catch (const std::exception& ex) {
    EvalResult result;
    result.ok = false;
    result.error = ex.what();
    return result;
  }
}

}  // namespace scheme
