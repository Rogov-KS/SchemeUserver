#pragma once

#include "object.hpp"

#include <cstddef>
#include <string>
#include <vector>

namespace scheme {

double ParseNumber(const std::string& token);
bool IsNumberToken(const std::string& token);
Expr ReadExpr(const std::vector<std::string>& tokens, std::size_t& position);

}  // namespace scheme
