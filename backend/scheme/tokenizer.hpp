#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace scheme {

std::vector<std::string> Tokenize(std::string_view input);

}  // namespace scheme
