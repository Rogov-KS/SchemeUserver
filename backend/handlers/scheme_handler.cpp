#include "scheme_handler.hpp"

#include <userver/formats/json.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <userver/server/http/http_status.hpp>

namespace handlers {

std::string SchemeHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext&) const {
  userver::formats::json::ValueBuilder response;

  userver::formats::json::Value payload;
  try {
    payload = userver::formats::json::FromString(request.RequestBody());
  } catch (const std::exception&) {
    request.GetHttpResponse().SetStatus(userver::server::http::HttpStatus::kBadRequest);
    response["ok"] = false;
    response["error"] = "invalid JSON payload";
    return userver::formats::json::ToString(response.ExtractValue());
  }

  if (!payload.HasMember("expression") || !payload["expression"].IsString()) {
    request.GetHttpResponse().SetStatus(userver::server::http::HttpStatus::kBadRequest);
    response["ok"] = false;
    response["error"] = "field 'expression' must be a string";
    return userver::formats::json::ToString(response.ExtractValue());
  }

  const auto expression = payload["expression"].As<std::string>();
  const auto eval_result = runtime_.Evaluate(expression);

  response["ok"] = eval_result.ok;
  response["expression"] = expression;
  if (eval_result.ok) {
    response["result"] = eval_result.output;
  } else {
    request.GetHttpResponse().SetStatus(userver::server::http::HttpStatus::kBadRequest);
    response["error"] = eval_result.error;
  }

  return userver::formats::json::ToString(response.ExtractValue());
}

}  // namespace handlers
