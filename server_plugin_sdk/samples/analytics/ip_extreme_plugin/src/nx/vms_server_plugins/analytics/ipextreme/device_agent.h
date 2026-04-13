#pragma once

#include <string>
#include <vector>
#include <deque>
#include <map>
#include <thread>
#include <mutex>
#include <atomic>

#include <nx/sdk/analytics/helpers/consuming_device_agent.h>
#include <nx/sdk/helpers/uuid_helper.h>

namespace nx {
namespace vms_server_plugins {
namespace analytics {
namespace ipextreme {

static const std::string kPersonObjectType = "nx.base.Person";
static const std::string kVehicleObjectType = "nx.base.Vehicle";
static const std::string kFaceObjectType = "nx.base.Face";
static const std::string kGenericObjectType = "ipextreme.obj.object";

struct Detection
{
    std::string trackId;
    std::string typeId;
    std::string areaName; //< name of the alarmed area (empty if not alarmed)
    float x = 0, y = 0, w = 0, h = 0;
    float confidence = 1.0f;
};

struct AreaAlarm
{
    std::string areaName;
    bool alarmed = false;
};

struct FrameEntry
{
    int64_t cameraTimestampUs; //< Camera PTS from ICompressedVideoPacket::timestampUs
    int64_t wallClockUs;       //< Steady-clock time when frame was received by plugin
};

struct DetectionEntry
{
    int64_t wallClockUs;
    std::vector<Detection> detections;
};

class DeviceAgent: public nx::sdk::analytics::ConsumingDeviceAgent
{
public:
    DeviceAgent(
        const nx::sdk::IDeviceInfo* deviceInfo,
        const std::string& cvHost,
        int cvPort);

    virtual ~DeviceAgent() override;

protected:
    virtual std::string manifestString() const override;

    virtual bool pushCompressedVideoFrame(
        nx::sdk::Ptr<const nx::sdk::analytics::ICompressedVideoPacket> videoFrame) override;

    virtual bool pullMetadataPackets(
        std::vector<nx::sdk::Ptr<nx::sdk::analytics::IMetadataPacket>>* metadataPackets) override;

    virtual nx::sdk::Result<const nx::sdk::ISettingsResponse*> settingsReceived() override;

private:
    std::vector<Detection> parseDetections(const std::string& raw);
    std::vector<AreaAlarm> parseAreaAlarms(const std::string& raw);
    void fetchLoop();
    void startFetchThread();
    void stopFetchThread();

private:
    std::string m_cvHost;
    int m_cvPort = 9000;
    int m_cvChannel = 1;
    int m_engineFps = 10;         //< configurable: IPX engine processing FPS
    int m_metadataOffsetMs = 0;   //< ms to add to metadata timestamp (negative = backward)
    std::string m_cameraId = {};

    // Background fetch thread
    std::thread m_fetchThread;
    std::atomic<bool> m_stopThread{false};

    // Synchronized ring buffers — both guarded by m_mutex
    std::mutex m_mutex;
    std::deque<FrameEntry>     m_frameBuffer;     // max 60 entries
    std::deque<DetectionEntry> m_detectionBuffer; // max 30 entries

    // Set by pushCompressedVideoFrame, consumed by pullMetadataPackets (same Nx media thread)
    bool    m_hasPendingFrame          = false;
    int64_t m_pendingCameraTimestampUs = 0;
    int64_t m_pendingWallClockUs       = 0;

    // Alarm state per area — tracks active/inactive transitions independently per area name
    std::map<std::string, bool>        m_areaAlarmState;
    // Causator trackId per area — the single object that triggered the alarm (empty = none)
    std::map<std::string, std::string> m_areaCausator;
};

} // namespace ipextreme
} // namespace analytics
} // namespace vms_server_plugins
} // namespace nx
