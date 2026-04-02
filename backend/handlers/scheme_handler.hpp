#pragma once

#include <string_view>

#include <userver/server/handlers/http_handler_base.hpp>

#include "../scheme/scheme_runtime.hpp"

namespace handlers {

class SchemeHandler final : public userver::server::handlers::HttpHandlerBase {
 public:
  static constexpr std::string_view kName = "handler-scheme";

  using HttpHandlerBase::HttpHandlerBase;

  std::string HandleRequestThrow(
      const userver::server::http::HttpRequest& request,
      userver::server::request::RequestContext& context) const override;

 private:
  scheme::SchemeRuntime runtime_;
};

}  // namespace handlers
