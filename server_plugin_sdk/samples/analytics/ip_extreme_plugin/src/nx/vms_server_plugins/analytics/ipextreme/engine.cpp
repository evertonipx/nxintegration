#include "engine.h"
#include "device_agent.h"

namespace nx {
namespace vms_server_plugins {
namespace analytics {
namespace ipextreme {

using namespace nx::sdk;
using namespace nx::sdk::analytics;

static const char* kCvHostSetting = "cvHost";
static const char* kCvPortSetting = "cvPort";

Engine::Engine():
    nx::sdk::analytics::Engine(/*enableOutput*/ true)
{
}

Engine::~Engine()
{
}

std::string Engine::manifestString() const
{
    return /*suppress newline*/ 1 + (const char*) R"json(
{
    "capabilities": ""
}
)json";
}

void Engine::doObtainDeviceAgent(
    Result<IDeviceAgent*>* outResult,
    const IDeviceInfo* deviceInfo)
{
    *outResult = new DeviceAgent(deviceInfo, m_cvHost, m_cvPort);
}

Result<const ISettingsResponse*> Engine::settingsReceived()
{
    const auto settings = currentSettings();
    auto it = settings.find(kCvHostSetting);
    if (it != settings.end() && !it->second.empty())
        m_cvHost = it->second;
    it = settings.find(kCvPortSetting);
    if (it != settings.end() && !it->second.empty())
    {
        try { m_cvPort = std::stoi(it->second); } catch (...) {}
    }
    return nullptr;
}

} // namespace ipextreme
} // namespace analytics
} // namespace vms_server_plugins
} // namespace nx
