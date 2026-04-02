#include "scheme_runtime.hpp"

#include <cmath>
#include <cctype>
#include <cstddef>
#include <exception>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

namespace scheme {
namespace {

struct Expr {
  std::string atom;
  std::vector<Expr> list;
};

struct EnvFrame;

struct ProcedureValue {
  std::vector<std::string> params;
  Expr body;
  std::shared_ptr<EnvFrame> closure;
};

enum class BuiltinId {
  Add,
  Mul,
  Sub,
  Div,
  Gt,
  Lt,
  Ge,
  Le,
  Eq,
};

using Value = std::variant<double, BuiltinId, std::shared_ptr<ProcedureValue>>;

struct EnvFrame : std::enable_shared_from_this<EnvFrame> {
  std::unordered_map<std::string, Value> bindings;
  std::shared_ptr<EnvFrame> parent;
};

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

std::string ValueToString(const Value& value) {
  if (const auto* num = std::get_if<double>(&value)) {
    return FormatNumber(*num);
  }
  if (std::holds_alternative<BuiltinId>(value)) {
    return "<builtin>";
  }
  if (std::holds_alternative<std::shared_ptr<ProcedureValue>>(value)) {
    return "<procedure>";
  }
  return "?";
}

double RequireNumber(const Value& value, const char* context) {
  if (const auto* num = std::get_if<double>(&value)) {
    return *num;
  }
  throw std::runtime_error(std::string(context) + ": expected number");
}

bool IsTruthy(const Value& value) {
  if (const auto* num = std::get_if<double>(&value)) {
    return *num != 0.0;
  }
  return true;
}

Value ApplyBuiltin(BuiltinId id, std::vector<Value> args) {
  switch (id) {
    case BuiltinId::Add: {
      double sum = 0.0;
      for (const auto& a : args) {
        sum += RequireNumber(a, "+");
      }
      return sum;
    }
    case BuiltinId::Mul: {
      double product = 1.0;
      for (const auto& a : args) {
        product *= RequireNumber(a, "*");
      }
      return product;
    }
    case BuiltinId::Sub:
      if (args.empty()) {
        throw std::runtime_error("'-' expects at least one argument");
      }
      if (args.size() == 1) {
        return -RequireNumber(args.front(), "-");
      }
      {
        double result = RequireNumber(args[0], "-");
        for (std::size_t i = 1; i < args.size(); ++i) {
          result -= RequireNumber(args[i], "-");
        }
        return result;
      }
    case BuiltinId::Div:
      if (args.empty()) {
        throw std::runtime_error("'/' expects at least one argument");
      }
      if (args.size() == 1) {
        const double v = RequireNumber(args.front(), "/");
        if (std::fabs(v) < 1e-12) {
          throw std::runtime_error("division by zero");
        }
        return 1.0 / v;
      }
      {
        double result = RequireNumber(args[0], "/");
        for (std::size_t i = 1; i < args.size(); ++i) {
          const double v = RequireNumber(args[i], "/");
          if (std::fabs(v) < 1e-12) {
            throw std::runtime_error("division by zero");
          }
          result /= v;
        }
        return result;
      }
    case BuiltinId::Gt:
      if (args.size() != 2) {
        throw std::runtime_error("'>' expects two arguments");
      }
      return RequireNumber(args[0], ">") > RequireNumber(args[1], ">") ? 1.0 : 0.0;
    case BuiltinId::Lt:
      if (args.size() != 2) {
        throw std::runtime_error("'<' expects two arguments");
      }
      return RequireNumber(args[0], "<") < RequireNumber(args[1], "<") ? 1.0 : 0.0;
    case BuiltinId::Ge:
      if (args.size() != 2) {
        throw std::runtime_error("'>=' expects two arguments");
      }
      return RequireNumber(args[0], ">=") >= RequireNumber(args[1], ">=") ? 1.0 : 0.0;
    case BuiltinId::Le:
      if (args.size() != 2) {
        throw std::runtime_error("'<=' expects two arguments");
      }
      return RequireNumber(args[0], "<=") <= RequireNumber(args[1], "<=") ? 1.0 : 0.0;
    case BuiltinId::Eq:
      if (args.size() != 2) {
        throw std::runtime_error("'=' expects two arguments");
      }
      {
        const double a = RequireNumber(args[0], "=");
        const double b = RequireNumber(args[1], "=");
        return std::fabs(a - b) < 1e-12 ? 1.0 : 0.0;
      }
  }
  throw std::runtime_error("internal builtin error");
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

Value Lookup(const std::string& name, const std::shared_ptr<EnvFrame>& env) {
  for (auto frame = env; frame; frame = frame->parent) {
    const auto it = frame->bindings.find(name);
    if (it != frame->bindings.end()) {
      return it->second;
    }
  }
  throw std::runtime_error("unknown identifier '" + name + "'");
}

Value EvalExpr(const Expr& expr, const std::shared_ptr<EnvFrame>& env);

Value ApplyProcedure(const std::shared_ptr<ProcedureValue>& proc, std::vector<Value> args) {
  if (args.size() != proc->params.size()) {
    throw std::runtime_error("wrong number of arguments to procedure");
  }
  const auto& closure = proc->closure;
  if (!closure) {
    throw std::runtime_error("procedure environment missing");
  }
  auto call_env = std::make_shared<EnvFrame>();
  call_env->parent = closure;
  for (std::size_t i = 0; i < proc->params.size(); ++i) {
    call_env->bindings[proc->params[i]] = std::move(args[i]);
  }
  return EvalExpr(proc->body, call_env);
}

Value EvalCall(const Expr& callee_expr, const std::vector<Expr>& arg_exprs,
               const std::shared_ptr<EnvFrame>& env) {
  const Value callee = EvalExpr(callee_expr, env);
  std::vector<Value> args;
  args.reserve(arg_exprs.size());
  for (const auto& a : arg_exprs) {
    args.push_back(EvalExpr(a, env));
  }

  if (const auto* id = std::get_if<BuiltinId>(&callee)) {
    return ApplyBuiltin(*id, std::move(args));
  }
  if (auto proc = std::get_if<std::shared_ptr<ProcedureValue>>(&callee)) {
    return ApplyProcedure(*proc, std::move(args));
  }
  throw std::runtime_error("not a procedure");
}

Value EvalList(const Expr& expr, const std::shared_ptr<EnvFrame>& env) {
  const auto& list = expr.list;
  if (list.empty()) {
    throw std::runtime_error("empty application");
  }

  if (!list[0].atom.empty() && list[0].list.empty()) {
    const std::string& op = list[0].atom;

    if (op == "if") {
      if (list.size() != 4) {
        throw std::runtime_error("if expects three arguments");
      }
      const Value cond = EvalExpr(list[1], env);
      if (IsTruthy(cond)) {
        return EvalExpr(list[2], env);
      }
      return EvalExpr(list[3], env);
    }

    if (op == "begin") {
      if (list.size() < 2) {
        throw std::runtime_error("begin expects at least one expression");
      }
      Value last;
      for (std::size_t i = 1; i < list.size(); ++i) {
        last = EvalExpr(list[i], env);
      }
      return last;
    }

    if (op == "define") {
      if (list.size() < 3) {
        throw std::runtime_error("define expects at least two arguments");
      }

      if (!list[1].list.empty()) {
        const Expr& signature = list[1];
        if (signature.list.empty()) {
          throw std::runtime_error("invalid function signature in define");
        }
        const std::string& name = signature.list[0].atom;
        if (name.empty()) {
          throw std::runtime_error("invalid function name in define");
        }
        std::vector<std::string> params;
        for (std::size_t i = 1; i < signature.list.size(); ++i) {
          if (signature.list[i].atom.empty() || !signature.list[i].list.empty()) {
            throw std::runtime_error("invalid parameter in define");
          }
          params.push_back(signature.list[i].atom);
        }

        Expr body;
        if (list.size() == 3) {
          body = list[2];
        } else {
          body.list.push_back({.atom = "begin"});
          for (std::size_t i = 2; i < list.size(); ++i) {
            body.list.push_back(list[i]);
          }
        }

        auto frame = std::make_shared<EnvFrame>();
        frame->parent = env;
        auto proc = std::make_shared<ProcedureValue>();
        proc->params = std::move(params);
        proc->body = std::move(body);
        proc->closure = frame;
        const Value wrapped = proc;
        frame->bindings[name] = wrapped;
        env->bindings[name] = wrapped;
        return wrapped;
      }

      if (list[1].atom.empty() || !list[1].list.empty()) {
        throw std::runtime_error("invalid define form");
      }
      const std::string& name = list[1].atom;
      const Value value = EvalExpr(list[2], env);
      env->bindings[name] = value;
      return value;
    }

    if (op == "lambda") {
      if (list.size() < 3) {
        throw std::runtime_error("lambda expects parameter list and body");
      }
      const Expr& params_expr = list[1];
      if (params_expr.list.empty()) {
        throw std::runtime_error("lambda expects parameter list");
      }
      std::vector<std::string> params;
      for (const auto& p : params_expr.list) {
        if (p.atom.empty() || !p.list.empty()) {
          throw std::runtime_error("invalid lambda parameter");
        }
        params.push_back(p.atom);
      }

      Expr body;
      if (list.size() == 3) {
        body = list[2];
      } else {
        body.list.push_back({.atom = "begin"});
        for (std::size_t i = 2; i < list.size(); ++i) {
          body.list.push_back(list[i]);
        }
      }

      auto proc = std::make_shared<ProcedureValue>();
      proc->params = std::move(params);
      proc->body = std::move(body);
      proc->closure = env;
      return proc;
    }
  }

  std::vector<Expr> arg_exprs;
  arg_exprs.reserve(list.size() - 1);
  for (std::size_t i = 1; i < list.size(); ++i) {
    arg_exprs.push_back(list[i]);
  }
  return EvalCall(list[0], arg_exprs, env);
}

Value EvalExpr(const Expr& expr, const std::shared_ptr<EnvFrame>& env) {
  if (!expr.atom.empty() && expr.list.empty()) {
    if (IsNumberToken(expr.atom)) {
      return ParseNumber(expr.atom);
    }
    return Lookup(expr.atom, env);
  }

  if (!expr.list.empty()) {
    return EvalList(expr, env);
  }

  throw std::runtime_error("invalid expression");
}

std::shared_ptr<EnvFrame> MakeRootEnv() {
  auto env = std::make_shared<EnvFrame>();
  env->parent = nullptr;

  env->bindings["+"] = BuiltinId::Add;
  env->bindings["*"] = BuiltinId::Mul;
  env->bindings["-"] = BuiltinId::Sub;
  env->bindings["/"] = BuiltinId::Div;
  env->bindings[">"] = BuiltinId::Gt;
  env->bindings["<"] = BuiltinId::Lt;
  env->bindings[">="] = BuiltinId::Ge;
  env->bindings["<="] = BuiltinId::Le;
  env->bindings["="] = BuiltinId::Eq;

  return env;
}

Value EvalProgram(std::vector<std::string> tokens) {
  auto env = MakeRootEnv();
  std::size_t position = 0;
  Value last;
  while (position < tokens.size()) {
    const Expr expr = ReadExpr(tokens, position);
    last = EvalExpr(expr, env);
  }
  return last;
}

}  // namespace

SchemeRuntime::EvalResult SchemeRuntime::Evaluate(std::string_view expression) const {
  try {
    auto tokens = Tokenize(expression);
    if (tokens.empty()) {
      throw std::runtime_error("empty expression");
    }
    const Value value = EvalProgram(std::move(tokens));

    EvalResult result;
    result.ok = true;
    result.output = ValueToString(value);
    return result;
  } catch (const std::exception& ex) {
    EvalResult result;
    result.ok = false;
    result.error = ex.what();
    return result;
  }
}

}  // namespace scheme
