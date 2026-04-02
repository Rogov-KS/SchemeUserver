#include "health_handler.hpp"

#include <userver/formats/json/value_builder.hpp>

namespace handlers {

std::string HealthHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest&,
    userver::server::request::RequestContext&) const {
  userver::formats::json::ValueBuilder response;
  response["ok"] = true;

  return userver::formats::json::ToString(response.ExtractValue());
}

}  // namespace handlers
