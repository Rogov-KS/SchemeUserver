#pragma once

#include "scheme_runtime.hpp"

#include <string_view>

namespace scheme {

SchemeRuntime::EvalResult EvaluateExpression(std::string_view expression);

}  // namespace scheme
