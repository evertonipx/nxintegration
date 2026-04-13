#include "integration.h"
#include "engine.h"

namespace nx {
namespace vms_server_plugins {
namespace analytics {
namespace ipextreme {

using namespace nx::sdk;
using namespace nx::sdk::analytics;

Result<IEngine*> Integration::doObtainEngine()
{
    return new Engine();
}

std::string Integration::manifestString() const
{
    return /*suppress newline*/ 1 + (const char*) R"json(
{
    "id": "ipextreme.analytics",
    "name": "IP Extreme Analytics",
    "description": "IP Extreme CV plugin — queries external CV engine and renders bounding boxes live.",
    "version": "1.0.0",
    "vendor": "IPExtreme"
}
)json";
}

} // namespace ipextreme
} // namespace analytics
} // namespace vms_server_plugins
} // namespace nx
