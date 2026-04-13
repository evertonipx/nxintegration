#pragma once

#include <string>
#include <nx/sdk/analytics/helpers/engine.h>

namespace nx {
namespace vms_server_plugins {
namespace analytics {
namespace ipextreme {

class Engine: public nx::sdk::analytics::Engine
{
public:
    Engine();
    virtual ~Engine() override;

    const std::string& cvHost() const { return m_cvHost; }
    int cvPort() const { return m_cvPort; }

protected:
    virtual std::string manifestString() const override;

    virtual void doObtainDeviceAgent(
        nx::sdk::Result<nx::sdk::analytics::IDeviceAgent*>* outResult,
        const nx::sdk::IDeviceInfo* deviceInfo) override;

    virtual nx::sdk::Result<const nx::sdk::ISettingsResponse*> settingsReceived() override;

private:
    std::string m_cvHost = "127.0.0.1";
    int m_cvPort = 5000;
};

} // namespace ipextreme
} // namespace analytics
} // namespace vms_server_plugins
} // namespace nx
