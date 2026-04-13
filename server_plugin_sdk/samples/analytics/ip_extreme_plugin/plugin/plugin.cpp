// IP Extreme Analytics Plugin entry point

#include <nx/vms_server_plugins/analytics/ipextreme/integration.h>

extern "C" NX_PLUGIN_API nx::sdk::IIntegration* createNxPlugin()
{
    return new nx::vms_server_plugins::analytics::ipextreme::Integration();
}
