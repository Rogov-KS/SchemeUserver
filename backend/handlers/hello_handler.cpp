#include "hello_handler.hpp"

#include <userver/formats/json/value_builder.hpp>

namespace handlers {

std::string HelloHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest&,
    userver::server::request::RequestContext&) const {
  userver::formats::json::ValueBuilder response;
  response["message"] = "Hello from SchemeUserver backend!";

  return userver::formats::json::ToString(response.ExtractValue());
}

}  // namespace handlers
