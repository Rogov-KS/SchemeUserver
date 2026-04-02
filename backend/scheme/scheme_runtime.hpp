#pragma once

#include <string>
#include <string_view>

namespace scheme {

class SchemeRuntime final {
 public:
  struct EvalResult {
    bool ok{false};
    std::string output;
    std::string error;
  };

  EvalResult Evaluate(std::string_view expression) const;
};

}  // namespace scheme
