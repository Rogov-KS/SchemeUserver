#include "scheme_runtime.hpp"

#include "eval.hpp"

namespace scheme {

SchemeRuntime::EvalResult SchemeRuntime::Evaluate(std::string_view expression) const {
  return EvaluateExpression(expression);
}

}  // namespace scheme
