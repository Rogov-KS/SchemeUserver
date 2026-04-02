#include <userver/components/minimal_server_component_list.hpp>
#include <userver/utils/daemon_run.hpp>

#include "handlers/health_handler.hpp"
#include "handlers/scheme_handler.hpp"

int main(int argc, char* argv[]) {
  auto component_list = userver::components::MinimalServerComponentList()
                            .Append<handlers::HealthHandler>()
                            .Append<handlers::SchemeHandler>();

  return userver::utils::DaemonMain(argc, argv, component_list);
}
