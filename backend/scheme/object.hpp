#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

namespace scheme {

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

}  // namespace scheme
