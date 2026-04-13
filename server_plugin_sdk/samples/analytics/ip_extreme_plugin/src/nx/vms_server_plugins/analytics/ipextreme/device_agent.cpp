#include "device_agent.h"

#include <algorithm>
#include <sstream>
#include <stdexcept>
#include <chrono>

#include <nx/sdk/analytics/helpers/object_metadata.h>
#include <nx/sdk/analytics/helpers/object_metadata_packet.h>
#include <nx/sdk/analytics/helpers/event_metadata.h>
#include <nx/sdk/analytics/helpers/event_metadata_packet.h>
#include <nx/sdk/helpers/attribute.h>
#include <nx/sdk/helpers/uuid_helper.h>

// Winsock TCP — nativo do Windows, sem dependências externas
#ifdef _WIN32
#   define WIN32_LEAN_AND_MEAN
#   define NOMINMAX
#   include <windows.h>
#   include <winsock2.h>
#   include <ws2tcpip.h>
#   pragma comment(lib, "ws2_32.lib")
#endif

namespace nx {
namespace vms_server_plugins {
namespace analytics {
namespace ipextreme {

using namespace nx::sdk;
using namespace nx::sdk::analytics;

DeviceAgent::DeviceAgent(
    const IDeviceInfo* deviceInfo,
    const std::string& cvHost,
    int cvPort)
    :
    ConsumingDeviceAgent(deviceInfo, /*enableOutput*/ true),
    m_cvHost(cvHost),
    m_cvPort(cvPort),
    m_cameraId([&]{
        std::string id = deviceInfo->id() ? deviceInfo->id() : "";
        if (!id.empty() && id.front() == '{') id = id.substr(1);
        if (!id.empty() && id.back() == '}') id.pop_back();
        return id;
    }())
{
    startFetchThread();
}

DeviceAgent::~DeviceAgent()
{
    stopFetchThread();
}

std::string DeviceAgent::manifestString() const
{
    return /*suppress newline*/ 1 + (const char*) R"json(
{
    "supportedTypes":
    [
        { "objectTypeId": "ipextreme.obj.person" },
        { "objectTypeId": "ipextreme.obj.bicycle" },
        { "objectTypeId": "ipextreme.obj.car" },
        { "objectTypeId": "ipextreme.obj.motorbike" },
        { "objectTypeId": "ipextreme.obj.aeroplane" },
        { "objectTypeId": "ipextreme.obj.bus" },
        { "objectTypeId": "ipextreme.obj.train" },
        { "objectTypeId": "ipextreme.obj.truck" },
        { "objectTypeId": "ipextreme.obj.boat" },
        { "objectTypeId": "ipextreme.obj.trafficlight" },
        { "objectTypeId": "ipextreme.obj.firehydrant" },
        { "objectTypeId": "ipextreme.obj.stopsign" },
        { "objectTypeId": "ipextreme.obj.parkingmeter" },
        { "objectTypeId": "ipextreme.obj.bench" },
        { "objectTypeId": "ipextreme.obj.bird" },
        { "objectTypeId": "ipextreme.obj.cat" },
        { "objectTypeId": "ipextreme.obj.dog" },
        { "objectTypeId": "ipextreme.obj.horse" },
        { "objectTypeId": "ipextreme.obj.sheep" },
        { "objectTypeId": "ipextreme.obj.cow" },
        { "objectTypeId": "ipextreme.obj.elephant" },
        { "objectTypeId": "ipextreme.obj.bear" },
        { "objectTypeId": "ipextreme.obj.zebra" },
        { "objectTypeId": "ipextreme.obj.giraffe" },
        { "objectTypeId": "ipextreme.obj.backpack" },
        { "objectTypeId": "ipextreme.obj.umbrella" },
        { "objectTypeId": "ipextreme.obj.handbag" },
        { "objectTypeId": "ipextreme.obj.tie" },
        { "objectTypeId": "ipextreme.obj.suitcase" },
        { "objectTypeId": "ipextreme.obj.frisbee" },
        { "objectTypeId": "ipextreme.obj.skis" },
        { "objectTypeId": "ipextreme.obj.snowboard" },
        { "objectTypeId": "ipextreme.obj.sportsball" },
        { "objectTypeId": "ipextreme.obj.kite" },
        { "objectTypeId": "ipextreme.obj.baseballbat" },
        { "objectTypeId": "ipextreme.obj.baseballglove" },
        { "objectTypeId": "ipextreme.obj.skateboard" },
        { "objectTypeId": "ipextreme.obj.surfboard" },
        { "objectTypeId": "ipextreme.obj.tennisracket" },
        { "objectTypeId": "ipextreme.obj.bottle" },
        { "objectTypeId": "ipextreme.obj.wineglass" },
        { "objectTypeId": "ipextreme.obj.cup" },
        { "objectTypeId": "ipextreme.obj.fork" },
        { "objectTypeId": "ipextreme.obj.knife" },
        { "objectTypeId": "ipextreme.obj.spoon" },
        { "objectTypeId": "ipextreme.obj.bowl" },
        { "objectTypeId": "ipextreme.obj.banana" },
        { "objectTypeId": "ipextreme.obj.apple" },
        { "objectTypeId": "ipextreme.obj.sandwich" },
        { "objectTypeId": "ipextreme.obj.orange" },
        { "objectTypeId": "ipextreme.obj.broccoli" },
        { "objectTypeId": "ipextreme.obj.carrot" },
        { "objectTypeId": "ipextreme.obj.hotdog" },
        { "objectTypeId": "ipextreme.obj.pizza" },
        { "objectTypeId": "ipextreme.obj.donut" },
        { "objectTypeId": "ipextreme.obj.cake" },
        { "objectTypeId": "ipextreme.obj.chair" },
        { "objectTypeId": "ipextreme.obj.sofa" },
        { "objectTypeId": "ipextreme.obj.pottedplant" },
        { "objectTypeId": "ipextreme.obj.bed" },
        { "objectTypeId": "ipextreme.obj.diningtable" },
        { "objectTypeId": "ipextreme.obj.toilet" },
        { "objectTypeId": "ipextreme.obj.tvmonitor" },
        { "objectTypeId": "ipextreme.obj.laptop" },
        { "objectTypeId": "ipextreme.obj.mouse" },
        { "objectTypeId": "ipextreme.obj.remote" },
        { "objectTypeId": "ipextreme.obj.keyboard" },
        { "objectTypeId": "ipextreme.obj.cellphone" },
        { "objectTypeId": "ipextreme.obj.microwave" },
        { "objectTypeId": "ipextreme.obj.oven" },
        { "objectTypeId": "ipextreme.obj.toaster" },
        { "objectTypeId": "ipextreme.obj.sink" },
        { "objectTypeId": "ipextreme.obj.refrigerator" },
        { "objectTypeId": "ipextreme.obj.book" },
        { "objectTypeId": "ipextreme.obj.clock" },
        { "objectTypeId": "ipextreme.obj.vase" },
        { "objectTypeId": "ipextreme.obj.scissors" },
        { "objectTypeId": "ipextreme.obj.teddybear" },
        { "objectTypeId": "ipextreme.obj.hairdrier" },
        { "objectTypeId": "ipextreme.obj.toothbrush" },
        { "objectTypeId": "ipextreme.obj.goggles" },
        { "objectTypeId": "ipextreme.obj.earprotection" },
        { "objectTypeId": "ipextreme.obj.mask" },
        { "objectTypeId": "ipextreme.obj.ear" },
        { "objectTypeId": "ipextreme.obj.frontalface" },
        { "objectTypeId": "ipextreme.obj.nose" },
        { "objectTypeId": "ipextreme.obj.hand" },
        { "objectTypeId": "ipextreme.obj.forklift" },
        { "objectTypeId": "ipextreme.obj.vest" },
        { "objectTypeId": "ipextreme.obj.boot" },
        { "objectTypeId": "ipextreme.obj.noboot" },
        { "objectTypeId": "ipextreme.obj.cone" },
        { "objectTypeId": "ipextreme.obj.stair" },
        { "objectTypeId": "ipextreme.obj.fall" },
        { "objectTypeId": "ipextreme.obj.fire" },
        { "objectTypeId": "ipextreme.obj.smoke" },
        { "objectTypeId": "ipextreme.obj.drop" },
        { "objectTypeId": "ipextreme.obj.suspect" },
        { "objectTypeId": "ipextreme.obj.gun" },
        { "objectTypeId": "ipextreme.obj.helmet" },
        { "objectTypeId": "ipextreme.obj.faceshield" },
        { "objectTypeId": "ipextreme.obj.fight" },
        { "objectTypeId": "ipextreme.obj.balaclava" },
        { "objectTypeId": "ipextreme.obj.shotgun" },
        { "objectTypeId": "ipextreme.obj.withmask" },
        { "objectTypeId": "ipextreme.obj.cap" },
        { "objectTypeId": "ipextreme.obj.hat" },
        { "objectTypeId": "ipextreme.obj.head" },
        { "objectTypeId": "ipextreme.obj.object" },
        { "eventTypeId": "ipextreme.analytics.alarm" }
    ],
    "typeLibrary":
    {
        "objectTypes":
        [
            { "id": "ipextreme.obj.person",        "name": "Person" },
            { "id": "ipextreme.obj.bicycle",       "name": "Bicycle" },
            { "id": "ipextreme.obj.car",           "name": "Car" },
            { "id": "ipextreme.obj.motorbike",     "name": "Motorbike" },
            { "id": "ipextreme.obj.aeroplane",     "name": "Aeroplane" },
            { "id": "ipextreme.obj.bus",           "name": "Bus" },
            { "id": "ipextreme.obj.train",         "name": "Train" },
            { "id": "ipextreme.obj.truck",         "name": "Truck" },
            { "id": "ipextreme.obj.boat",          "name": "Boat" },
            { "id": "ipextreme.obj.trafficlight",  "name": "Traffic Light" },
            { "id": "ipextreme.obj.firehydrant",   "name": "Fire Hydrant" },
            { "id": "ipextreme.obj.stopsign",      "name": "Stop Sign" },
            { "id": "ipextreme.obj.parkingmeter",  "name": "Parking Meter" },
            { "id": "ipextreme.obj.bench",         "name": "Bench" },
            { "id": "ipextreme.obj.bird",          "name": "Bird" },
            { "id": "ipextreme.obj.cat",           "name": "Cat" },
            { "id": "ipextreme.obj.dog",           "name": "Dog" },
            { "id": "ipextreme.obj.horse",         "name": "Horse" },
            { "id": "ipextreme.obj.sheep",         "name": "Sheep" },
            { "id": "ipextreme.obj.cow",           "name": "Cow" },
            { "id": "ipextreme.obj.elephant",      "name": "Elephant" },
            { "id": "ipextreme.obj.bear",          "name": "Bear" },
            { "id": "ipextreme.obj.zebra",         "name": "Zebra" },
            { "id": "ipextreme.obj.giraffe",       "name": "Giraffe" },
            { "id": "ipextreme.obj.backpack",      "name": "Backpack" },
            { "id": "ipextreme.obj.umbrella",      "name": "Umbrella" },
            { "id": "ipextreme.obj.handbag",       "name": "Handbag" },
            { "id": "ipextreme.obj.tie",           "name": "Tie" },
            { "id": "ipextreme.obj.suitcase",      "name": "Suitcase" },
            { "id": "ipextreme.obj.frisbee",       "name": "Frisbee" },
            { "id": "ipextreme.obj.skis",          "name": "Skis" },
            { "id": "ipextreme.obj.snowboard",     "name": "Snowboard" },
            { "id": "ipextreme.obj.sportsball",    "name": "Sports Ball" },
            { "id": "ipextreme.obj.kite",          "name": "Kite" },
            { "id": "ipextreme.obj.baseballbat",   "name": "Baseball Bat" },
            { "id": "ipextreme.obj.baseballglove", "name": "Baseball Glove" },
            { "id": "ipextreme.obj.skateboard",    "name": "Skateboard" },
            { "id": "ipextreme.obj.surfboard",     "name": "Surfboard" },
            { "id": "ipextreme.obj.tennisracket",  "name": "Tennis Racket" },
            { "id": "ipextreme.obj.bottle",        "name": "Bottle" },
            { "id": "ipextreme.obj.wineglass",     "name": "Wine Glass" },
            { "id": "ipextreme.obj.cup",           "name": "Cup" },
            { "id": "ipextreme.obj.fork",          "name": "Fork" },
            { "id": "ipextreme.obj.knife",         "name": "Knife" },
            { "id": "ipextreme.obj.spoon",         "name": "Spoon" },
            { "id": "ipextreme.obj.bowl",          "name": "Bowl" },
            { "id": "ipextreme.obj.banana",        "name": "Banana" },
            { "id": "ipextreme.obj.apple",         "name": "Apple" },
            { "id": "ipextreme.obj.sandwich",      "name": "Sandwich" },
            { "id": "ipextreme.obj.orange",        "name": "Orange" },
            { "id": "ipextreme.obj.broccoli",      "name": "Broccoli" },
            { "id": "ipextreme.obj.carrot",        "name": "Carrot" },
            { "id": "ipextreme.obj.hotdog",        "name": "Hot Dog" },
            { "id": "ipextreme.obj.pizza",         "name": "Pizza" },
            { "id": "ipextreme.obj.donut",         "name": "Donut" },
            { "id": "ipextreme.obj.cake",          "name": "Cake" },
            { "id": "ipextreme.obj.chair",         "name": "Chair" },
            { "id": "ipextreme.obj.sofa",          "name": "Sofa" },
            { "id": "ipextreme.obj.pottedplant",   "name": "Potted Plant" },
            { "id": "ipextreme.obj.bed",           "name": "Bed" },
            { "id": "ipextreme.obj.diningtable",   "name": "Dining Table" },
            { "id": "ipextreme.obj.toilet",        "name": "Toilet" },
            { "id": "ipextreme.obj.tvmonitor",     "name": "TV Monitor" },
            { "id": "ipextreme.obj.laptop",        "name": "Laptop" },
            { "id": "ipextreme.obj.mouse",         "name": "Mouse" },
            { "id": "ipextreme.obj.remote",        "name": "Remote" },
            { "id": "ipextreme.obj.keyboard",      "name": "Keyboard" },
            { "id": "ipextreme.obj.cellphone",     "name": "Cell Phone" },
            { "id": "ipextreme.obj.microwave",     "name": "Microwave" },
            { "id": "ipextreme.obj.oven",          "name": "Oven" },
            { "id": "ipextreme.obj.toaster",       "name": "Toaster" },
            { "id": "ipextreme.obj.sink",          "name": "Sink" },
            { "id": "ipextreme.obj.refrigerator",  "name": "Refrigerator" },
            { "id": "ipextreme.obj.book",          "name": "Book" },
            { "id": "ipextreme.obj.clock",         "name": "Clock" },
            { "id": "ipextreme.obj.vase",          "name": "Vase" },
            { "id": "ipextreme.obj.scissors",      "name": "Scissors" },
            { "id": "ipextreme.obj.teddybear",     "name": "Teddy Bear" },
            { "id": "ipextreme.obj.hairdrier",     "name": "Hair Drier" },
            { "id": "ipextreme.obj.toothbrush",    "name": "Toothbrush" },
            { "id": "ipextreme.obj.goggles",       "name": "Goggles" },
            { "id": "ipextreme.obj.earprotection", "name": "Ear Protection" },
            { "id": "ipextreme.obj.mask",          "name": "Mask" },
            { "id": "ipextreme.obj.ear",           "name": "Ear" },
            { "id": "ipextreme.obj.frontalface",   "name": "Frontal Face" },
            { "id": "ipextreme.obj.nose",          "name": "Nose" },
            { "id": "ipextreme.obj.hand",          "name": "Hand" },
            { "id": "ipextreme.obj.forklift",      "name": "Forklift" },
            { "id": "ipextreme.obj.vest",          "name": "Vest" },
            { "id": "ipextreme.obj.boot",          "name": "Boot" },
            { "id": "ipextreme.obj.noboot",        "name": "No Boot" },
            { "id": "ipextreme.obj.cone",          "name": "Cone" },
            { "id": "ipextreme.obj.stair",         "name": "Stair" },
            { "id": "ipextreme.obj.fall",          "name": "Fall" },
            { "id": "ipextreme.obj.fire",          "name": "Fire" },
            { "id": "ipextreme.obj.smoke",         "name": "Smoke" },
            { "id": "ipextreme.obj.drop",          "name": "Drop" },
            { "id": "ipextreme.obj.suspect",       "name": "Suspect" },
            { "id": "ipextreme.obj.gun",           "name": "Gun" },
            { "id": "ipextreme.obj.helmet",        "name": "Helmet" },
            { "id": "ipextreme.obj.faceshield",    "name": "Face Shield" },
            { "id": "ipextreme.obj.fight",         "name": "Fight" },
            { "id": "ipextreme.obj.balaclava",     "name": "Balaclava" },
            { "id": "ipextreme.obj.shotgun",       "name": "Shotgun" },
            { "id": "ipextreme.obj.withmask",      "name": "With Mask" },
            { "id": "ipextreme.obj.cap",           "name": "Cap" },
            { "id": "ipextreme.obj.hat",           "name": "Hat" },
            { "id": "ipextreme.obj.head",          "name": "Head" },
            { "id": "ipextreme.obj.object",        "name": "Object" }
        ],
        "eventTypes":
        [
            {
                "id": "ipextreme.analytics.alarm",
                "name": "IPX Alarm",
                "flags": "stateDependent|regionDependent"
            }
        ]
    },
    "deviceAgentSettingsModel":
    {
        "type": "Settings",
        "items":
        [
            {
                "type": "TextField",
                "name": "cvHost",
                "caption": "IPX Engine Host",
                "description": "Hostname or IP of the IPX engine",
                "defaultValue": "127.0.0.1"
            },
            {
                "type": "SpinBox",
                "name": "cvPort",
                "caption": "IPX Engine Port",
                "description": "TCP port of the IPX engine",
                "defaultValue": 9000,
                "minValue": 1,
                "maxValue": 65535
            },
            {
                "type": "SpinBox",
                "name": "cvChannel",
                "caption": "IPX Channel",
                "description": "Camera channel number in the IPX engine",
                "defaultValue": 1,
                "minValue": 1,
                "maxValue": 256
            },
            {
                "type": "SpinBox",
                "name": "engineFps",
                "caption": "Engine FPS",
                "description": "Processing FPS of the IPX engine for this camera (check engine console output)",
                "defaultValue": 10,
                "minValue": 1,
                "maxValue": 60
            },
            {
                "type": "SpinBox",
                "name": "metadataOffsetMs",
                "caption": "Metadata Timestamp Offset (ms)",
                "description": "Compensate engine latency. Positive values reduce delay (bbox appears sooner). If bbox still trails, increase in steps of 100ms. Default 0.",
                "defaultValue": 0,
                "minValue": -2000,
                "maxValue": 2000
            }
        ]
    }
}
)json";
}

bool DeviceAgent::pushCompressedVideoFrame(
    Ptr<const ICompressedVideoPacket> videoFrame)
{
    const int64_t cameraTs = videoFrame->timestampUs();
    const int64_t wallNow  = std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();

    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_frameBuffer.push_back({cameraTs, wallNow});
        if (m_frameBuffer.size() > 30)  //< ~1.2 s at 25 FPS — covers high engine latency
            m_frameBuffer.pop_front();
    }

    m_pendingCameraTimestampUs = cameraTs;
    m_pendingWallClockUs       = wallNow;
    m_hasPendingFrame          = true;
    return true;
}

bool DeviceAgent::pullMetadataPackets(
    std::vector<Ptr<IMetadataPacket>>* metadataPackets)
{
    // Metadata is pushed directly from fetchLoop via pushMetadataPacket().
    // Emit an empty packet every frame so Nx clears ghost boxes immediately
    // when objects leave the scene.
    if (!m_hasPendingFrame)
        return true;
    m_hasPendingFrame = false;

    // Empty packet per camera frame — clears ghost boxes when objects leave the scene.
    // durationUs matches one camera frame (~40ms at 25fps) so it expires cleanly.
    const auto packet = makePtr<ObjectMetadataPacket>();
    packet->setTimestampUs(m_pendingCameraTimestampUs);
    packet->setDurationUs((1000000 / m_engineFps) * 8 / 10);
    metadataPackets->push_back(packet);
    return true;
}

nx::sdk::Result<const nx::sdk::ISettingsResponse*> DeviceAgent::settingsReceived()
{
    const auto settings = currentSettings();
    auto it = settings.find("cvHost");
    if (it != settings.end() && !it->second.empty())
        m_cvHost = it->second;
    it = settings.find("cvPort");
    if (it != settings.end() && !it->second.empty())
    {
        try { m_cvPort = std::stoi(it->second); } catch (...) {}
    }
    it = settings.find("cvChannel");
    if (it != settings.end() && !it->second.empty())
    {
        try { m_cvChannel = std::stoi(it->second); } catch (...) {}
    }
    it = settings.find("engineFps");
    if (it != settings.end() && !it->second.empty())
    {
        try {
            int fps = std::stoi(it->second);
            if (fps >= 1 && fps <= 60) m_engineFps = fps;
        } catch (...) {}
    }
    it = settings.find("metadataOffsetMs");
    if (it != settings.end() && !it->second.empty())
    {
        try { m_metadataOffsetMs = std::stoi(it->second); } catch (...) {}
    }

    // Restart thread with new settings
    stopFetchThread();
    startFetchThread();

    return nullptr;
}

// ---------------------------------------------------------------------------
// Background fetch thread — keeps a persistent TCP connection to the IPX engine
// Sends "ID=<channel>\r\n" repeatedly and reads responses
// ---------------------------------------------------------------------------

void DeviceAgent::startFetchThread()
{
    m_stopThread = false;
    m_fetchThread = std::thread(&DeviceAgent::fetchLoop, this);
}

void DeviceAgent::stopFetchThread()
{
    m_stopThread = true;
    if (m_fetchThread.joinable())
        m_fetchThread.join();
}

void DeviceAgent::fetchLoop()
{
#ifdef _WIN32
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    while (!m_stopThread)
    {
        // --- Connect ---
        struct addrinfo hints = {}, *res = nullptr;
        hints.ai_family   = AF_INET;
        hints.ai_socktype = SOCK_STREAM;

        std::string host, portStr;
        int channel;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            host    = m_cvHost;
            channel = m_cvChannel;
        }
        portStr = std::to_string(m_cvPort);

        if (getaddrinfo(host.c_str(), portStr.c_str(), &hints, &res) != 0)
        {
            std::this_thread::sleep_for(std::chrono::seconds(2));
            continue;
        }

        SOCKET sock = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
        if (sock == INVALID_SOCKET)
        {
            freeaddrinfo(res);
            std::this_thread::sleep_for(std::chrono::seconds(2));
            continue;
        }

        // Recv timeout 10ms — low latency polling
        DWORD rcvTimeout = 10;
        DWORD sndTimeout = 2000;
        setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&rcvTimeout, sizeof(rcvTimeout));
        setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&sndTimeout, sizeof(sndTimeout));
        // Disable Nagle algorithm — send data immediately without buffering
        BOOL noDelay = TRUE;
        setsockopt(sock, IPPROTO_TCP, TCP_NODELAY, (const char*)&noDelay, sizeof(noDelay));

        if (connect(sock, res->ai_addr, (int)res->ai_addrlen) != 0)
        {
            closesocket(sock);
            freeaddrinfo(res);
            std::this_thread::sleep_for(std::chrono::seconds(2));
            continue;
        }
        freeaddrinfo(res);

        // Send subscription request once — API streams responses continuously
        const std::string req = "ID=" + std::to_string(channel) + "\r\n";
        if (send(sock, req.c_str(), (int)req.size(), 0) == SOCKET_ERROR)
        {
            closesocket(sock);
            std::this_thread::sleep_for(std::chrono::seconds(1));
            continue;
        }

        // Stream reading loop — accumulate data and extract complete blocks as they arrive
        std::string streamBuf;
        streamBuf.reserve(65536);
        bool connLost = false;
        char buf[8192];

        // Watchdog: if no complete block received for 10s, reconnect
        const int64_t kWatchdogUs = 10000000LL;
        int64_t lastBlockUs = std::chrono::duration_cast<std::chrono::microseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count();

        while (!m_stopThread)
        {
            // Watchdog check
            {
                const int64_t nowUs = std::chrono::duration_cast<std::chrono::microseconds>(
                    std::chrono::steady_clock::now().time_since_epoch()).count();
                if (nowUs - lastBlockUs > kWatchdogUs)
                {
                    connLost = true;
                    break;
                }
            }

            int n = recv(sock, buf, sizeof(buf) - 1, 0);
            if (n > 0)
            {
                buf[n] = '\0';
                streamBuf.append(buf, n);

                // Process all complete blocks in the buffer
                const std::string beginTag = "---IPX-BEGIN---";
                const std::string endTag   = "---IPX-END---";
                while (true)
                {
                    auto epos = streamBuf.find(endTag);
                    if (epos == std::string::npos) break;
                    auto bpos = streamBuf.rfind(beginTag, epos);
                    if (bpos == std::string::npos) { streamBuf.erase(0, epos + endTag.size()); break; }

                    // Extract and parse this block
                    const std::string block = streamBuf.substr(0, epos + endTag.size());
                    auto dets = parseDetections(block);
                    lastBlockUs = std::chrono::duration_cast<std::chrono::microseconds>(
                        std::chrono::steady_clock::now().time_since_epoch()).count();

                    // In live view, Nx displays the most recent video frame.
                    // The engine result describes objects visible ~now, so attach metadata
                    // to the most recent camera frame in the buffer — not the frame the
                    // engine actually processed (which is already in the past).
                    int64_t cameraTsUs = 0;
                    int64_t frameDuration = 40000;
                    {
                        const int64_t wallNow = std::chrono::duration_cast<std::chrono::microseconds>(
                            std::chrono::steady_clock::now().time_since_epoch()).count();
                        std::lock_guard<std::mutex> lock(m_mutex);

                        m_detectionBuffer.push_back({wallNow, dets});
                        if (m_detectionBuffer.size() > 5)
                            m_detectionBuffer.pop_front();

                        // Use the most recent camera frame — aligns with live view.
                        // Subtract offset: positive offset = pull timestamp backward =
                        // Nx shows the bbox earlier (without waiting for a future timestamp).
                        if (!m_frameBuffer.empty())
                            cameraTsUs = m_frameBuffer.back().cameraTimestampUs
                                       - (int64_t)m_metadataOffsetMs * 1000LL;

                        if (m_frameBuffer.size() >= 2)
                        {
                            int64_t d = m_frameBuffer.back().cameraTimestampUs
                                      - m_frameBuffer[m_frameBuffer.size() - 2].cameraTimestampUs;
                            if (d > 0 && d < 200000) frameDuration = d;
                        }
                    }

                    if (cameraTsUs > 0 && !dets.empty())
                    {
                        // durationUs: 80% of one engine interval so stale tracks expire
                        // slightly before the next packet arrives — eliminates ghost overlap.
                        const int64_t pktDuration = (1000000 / m_engineFps) * 8 / 10;
                        const auto packet = makePtr<ObjectMetadataPacket>();
                        packet->setTimestampUs(cameraTsUs);
                        packet->setDurationUs(pktDuration);

                        for (const auto& det : dets)
                        {
                            const auto obj = makePtr<ObjectMetadata>();
                            const bool isAlarmed = !det.areaName.empty();
                            obj->setTypeId(det.typeId);
                            {
                                uint64_t h1 = 14695981039346656037ULL;
                                uint64_t h2 = 14695981039346656037ULL;
                                for (std::size_t i = 0; i < det.trackId.size(); ++i)
                                {
                                    if (i < det.trackId.size() / 2 + 1)
                                        h1 = (h1 ^ (unsigned char)det.trackId[i]) * 1099511628211ULL;
                                    else
                                        h2 = (h2 ^ (unsigned char)det.trackId[i]) * 1099511628211ULL;
                                }
                                uint8_t bytes[16] = {};
                                for (int i = 0; i < 8; ++i) bytes[i]     = (uint8_t)(h1 >> (i * 8));
                                for (int i = 0; i < 8; ++i) bytes[8 + i] = (uint8_t)(h2 >> (i * 8));
                                bytes[6] = (bytes[6] & 0x0F) | 0x40;
                                bytes[8] = (bytes[8] & 0x3F) | 0x80;
                                obj->setTrackId(Uuid(bytes));
                            }
                            obj->setBoundingBox(Rect(det.x, det.y, det.w, det.h));
                            obj->setConfidence(det.confidence);
                            // nx.sys.color controls the bounding box color in the NX client.
                            // Yellow = normal detection, Red = object inside an alarmed area.
                            obj->addAttribute(makePtr<nx::sdk::Attribute>(
                                "nx.sys.color", isAlarmed ? "Red" : "Yellow"));
                            if (isAlarmed)
                                obj->addAttribute(makePtr<nx::sdk::Attribute>("Area", det.areaName));
                            packet->addItem(obj);
                        }
                        pushMetadataPacket(packet);

                        // Fire one alarm event per area on state transition (0→1 or 1→0).
                        // Each area fires independently so NX rules can filter by AreaName caption.
                        const auto areaAlarms = parseAreaAlarms(block);
                        for (const auto& aa : areaAlarms)
                        {
                            const bool prev = m_areaAlarmState[aa.areaName];
                            if (aa.alarmed == prev)
                                continue; //< no transition, skip

                            m_areaAlarmState[aa.areaName] = aa.alarmed;

                            const auto evtPacket = makePtr<EventMetadataPacket>();
                            evtPacket->setTimestampUs(cameraTsUs);
                            evtPacket->setDurationUs(0);
                            const auto evt = makePtr<EventMetadata>();
                            evt->setTypeId("ipextreme.analytics.alarm");
                            evt->setIsActive(aa.alarmed);
                            evt->setCaption(aa.areaName);
                            evt->setDescription(aa.alarmed
                                ? aa.areaName + " alarmed"
                                : aa.areaName + " cleared");
                            evtPacket->addItem(evt);
                            pushMetadataPacket(evtPacket);
                        }
                    }

                    // Discard processed data, keep remainder
                    streamBuf.erase(0, epos + endTag.size());
                }

                // Prevent buffer from growing unbounded
                if (streamBuf.size() > 512 * 1024)
                    streamBuf.clear();
            }
            else if (n == 0)
            {
                connLost = true;
                break;
            }
            else
            {
                int err = WSAGetLastError();
                if (err == WSAETIMEDOUT || err == WSAEINTR)
                    continue;
                connLost = true;
                break;
            }
        }
        (void)connLost;

        closesocket(sock);
        if (!m_stopThread)
            std::this_thread::sleep_for(std::chrono::seconds(1)); // reconnect delay
    }

    WSACleanup();
#endif
}

// ---------------------------------------------------------------------------
// Parsers
// ---------------------------------------------------------------------------

static std::string ipxStringValue(const std::string& json, const std::string& key)
{
    const std::string search = "\"" + key + "\"";
    auto pos = json.find(search);
    if (pos == std::string::npos) return {};
    pos = json.find(':', pos + search.size());
    if (pos == std::string::npos) return {};
    ++pos;
    while (pos < json.size() && (json[pos] == ' ' || json[pos] == '\t' || json[pos] == '\n' || json[pos] == '\r')) ++pos;
    if (pos >= json.size()) return {};
    if (json[pos] == '"')
    {
        auto end = json.find('"', pos + 1);
        if (end == std::string::npos) return {};
        return json.substr(pos + 1, end - pos - 1);
    }
    auto end = json.find_first_of(",}\n", pos);
    std::string val = json.substr(pos, end == std::string::npos ? std::string::npos : end - pos);
    val.erase(val.find_last_not_of(" \t\r\n") + 1);
    return val;
}

static std::vector<std::string> ipxSplitObjects(const std::string& json)
{
    std::vector<std::string> objects;
    int depth = 0;
    std::size_t start = std::string::npos;
    for (std::size_t i = 0; i < json.size(); ++i)
    {
        if (json[i] == '{') {
            if (depth == 0) start = i;
            ++depth;
        } else if (json[i] == '}') {
            --depth;
            if (depth == 0 && start != std::string::npos)
                objects.push_back(json.substr(start, i - start + 1));
        }
    }
    return objects;
}

static std::string ipxArrayValue(const std::string& json, const std::string& key)
{
    const std::string search = "\"" + key + "\"";
    auto pos = json.find(search);
    if (pos == std::string::npos) return {};
    pos = json.find('[', pos + search.size());
    if (pos == std::string::npos) return {};
    int depth = 0;
    for (std::size_t i = pos; i < json.size(); ++i)
    {
        if (json[i] == '[') ++depth;
        else if (json[i] == ']') { --depth; if (depth == 0) return json.substr(pos, i - pos + 1); }
    }
    return {};
}

static std::string ipxTypeToNx(const std::string& t)
{
    // COCO classes
    if (t == "person")         return "ipextreme.obj.person";
    if (t == "bicycle")        return "ipextreme.obj.bicycle";
    if (t == "car")            return "ipextreme.obj.car";
    if (t == "motorbike")      return "ipextreme.obj.motorbike";
    if (t == "aeroplane")      return "ipextreme.obj.aeroplane";
    if (t == "bus")            return "ipextreme.obj.bus";
    if (t == "train")          return "ipextreme.obj.train";
    if (t == "truck")          return "ipextreme.obj.truck";
    if (t == "boat")           return "ipextreme.obj.boat";
    if (t == "traffic light")  return "ipextreme.obj.trafficlight";
    if (t == "fire hydrant")   return "ipextreme.obj.firehydrant";
    if (t == "stop sign")      return "ipextreme.obj.stopsign";
    if (t == "parking meter")  return "ipextreme.obj.parkingmeter";
    if (t == "bench")          return "ipextreme.obj.bench";
    if (t == "bird")           return "ipextreme.obj.bird";
    if (t == "cat")            return "ipextreme.obj.cat";
    if (t == "dog")            return "ipextreme.obj.dog";
    if (t == "horse")          return "ipextreme.obj.horse";
    if (t == "sheep")          return "ipextreme.obj.sheep";
    if (t == "cow")            return "ipextreme.obj.cow";
    if (t == "elephant")       return "ipextreme.obj.elephant";
    if (t == "bear")           return "ipextreme.obj.bear";
    if (t == "zebra")          return "ipextreme.obj.zebra";
    if (t == "giraffe")        return "ipextreme.obj.giraffe";
    if (t == "backpack")       return "ipextreme.obj.backpack";
    if (t == "umbrella")       return "ipextreme.obj.umbrella";
    if (t == "handbag")        return "ipextreme.obj.handbag";
    if (t == "tie")            return "ipextreme.obj.tie";
    if (t == "suitcase")       return "ipextreme.obj.suitcase";
    if (t == "frisbee")        return "ipextreme.obj.frisbee";
    if (t == "skis")           return "ipextreme.obj.skis";
    if (t == "snowboard")      return "ipextreme.obj.snowboard";
    if (t == "sports ball")    return "ipextreme.obj.sportsball";
    if (t == "kite")           return "ipextreme.obj.kite";
    if (t == "baseball bat")   return "ipextreme.obj.baseballbat";
    if (t == "baseball glove") return "ipextreme.obj.baseballglove";
    if (t == "skateboard")     return "ipextreme.obj.skateboard";
    if (t == "surfboard")      return "ipextreme.obj.surfboard";
    if (t == "tennis racket")  return "ipextreme.obj.tennisracket";
    if (t == "bottle")         return "ipextreme.obj.bottle";
    if (t == "wine glass")     return "ipextreme.obj.wineglass";
    if (t == "cup")            return "ipextreme.obj.cup";
    if (t == "fork")           return "ipextreme.obj.fork";
    if (t == "knife")          return "ipextreme.obj.knife";
    if (t == "spoon")          return "ipextreme.obj.spoon";
    if (t == "bowl")           return "ipextreme.obj.bowl";
    if (t == "banana")         return "ipextreme.obj.banana";
    if (t == "apple")          return "ipextreme.obj.apple";
    if (t == "sandwich")       return "ipextreme.obj.sandwich";
    if (t == "orange")         return "ipextreme.obj.orange";
    if (t == "broccoli")       return "ipextreme.obj.broccoli";
    if (t == "carrot")         return "ipextreme.obj.carrot";
    if (t == "hot dog")        return "ipextreme.obj.hotdog";
    if (t == "pizza")          return "ipextreme.obj.pizza";
    if (t == "donut")          return "ipextreme.obj.donut";
    if (t == "cake")           return "ipextreme.obj.cake";
    if (t == "chair")          return "ipextreme.obj.chair";
    if (t == "sofa")           return "ipextreme.obj.sofa";
    if (t == "pottedplant")    return "ipextreme.obj.pottedplant";
    if (t == "bed")            return "ipextreme.obj.bed";
    if (t == "diningtable")    return "ipextreme.obj.diningtable";
    if (t == "toilet")         return "ipextreme.obj.toilet";
    if (t == "tvmonitor")      return "ipextreme.obj.tvmonitor";
    if (t == "laptop")         return "ipextreme.obj.laptop";
    if (t == "mouse")          return "ipextreme.obj.mouse";
    if (t == "remote")         return "ipextreme.obj.remote";
    if (t == "keyboard")       return "ipextreme.obj.keyboard";
    if (t == "cell phone")     return "ipextreme.obj.cellphone";
    if (t == "microwave")      return "ipextreme.obj.microwave";
    if (t == "oven")           return "ipextreme.obj.oven";
    if (t == "toaster")        return "ipextreme.obj.toaster";
    if (t == "sink")           return "ipextreme.obj.sink";
    if (t == "refrigerator")   return "ipextreme.obj.refrigerator";
    if (t == "book")           return "ipextreme.obj.book";
    if (t == "clock")          return "ipextreme.obj.clock";
    if (t == "vase")           return "ipextreme.obj.vase";
    if (t == "scissors")       return "ipextreme.obj.scissors";
    if (t == "teddy bear")     return "ipextreme.obj.teddybear";
    if (t == "hair drier")     return "ipextreme.obj.hairdrier";
    if (t == "toothbrush")     return "ipextreme.obj.toothbrush";
    // IPX custom classes
    if (t == "goggles")        return "ipextreme.obj.goggles";
    if (t == "earprotection")  return "ipextreme.obj.earprotection";
    if (t == "mask")           return "ipextreme.obj.mask";
    if (t == "ear")            return "ipextreme.obj.ear";
    if (t == "frontalface")    return "ipextreme.obj.frontalface";
    if (t == "nose")           return "ipextreme.obj.nose";
    if (t == "hand")           return "ipextreme.obj.hand";
    if (t == "forklift")       return "ipextreme.obj.forklift";
    if (t == "vest")           return "ipextreme.obj.vest";
    if (t == "boot")           return "ipextreme.obj.boot";
    if (t == "noBoot")         return "ipextreme.obj.noboot";
    if (t == "cone")           return "ipextreme.obj.cone";
    if (t == "stair")          return "ipextreme.obj.stair";
    if (t == "fall")           return "ipextreme.obj.fall";
    if (t == "fire")           return "ipextreme.obj.fire";
    if (t == "smoke")          return "ipextreme.obj.smoke";
    if (t == "drop")           return "ipextreme.obj.drop";
    if (t == "suspect")        return "ipextreme.obj.suspect";
    if (t == "gun")            return "ipextreme.obj.gun";
    if (t == "helmet")         return "ipextreme.obj.helmet";
    if (t == "face_shield")    return "ipextreme.obj.faceshield";
    if (t == "fight")          return "ipextreme.obj.fight";
    if (t == "balaclava")      return "ipextreme.obj.balaclava";
    if (t == "shotgun")        return "ipextreme.obj.shotgun";
    if (t == "with_helmet")    return "ipextreme.obj.helmet";
    if (t == "with_mask")      return "ipextreme.obj.withmask";
    if (t == "cap")            return "ipextreme.obj.cap";
    if (t == "hat")            return "ipextreme.obj.hat";
    if (t == "head")           return "ipextreme.obj.head";
    return "ipextreme.obj.object";
}

std::vector<AreaAlarm> DeviceAgent::parseAreaAlarms(const std::string& raw)
{
    const std::string beginTag = "---IPX-BEGIN---";
    const std::string endTag   = "---IPX-END---";

    auto e = raw.rfind(endTag);
    if (e == std::string::npos) return {};
    auto b = raw.rfind(beginTag, e);
    if (b == std::string::npos || e <= b) return {};
    const std::string json = raw.substr(b + beginTag.size(), e - b - beginTag.size());

    std::vector<AreaAlarm> result;
    const std::string areasArr = ipxArrayValue(json, "Areas");
    if (areasArr.empty()) return result;

    for (const auto& area : ipxSplitObjects(areasArr))
    {
        const std::string aname = ipxStringValue(area, "AreaName");
        if (aname.empty()) continue;
        AreaAlarm aa;
        aa.areaName = aname;
        aa.alarmed  = (ipxStringValue(area, "Alarmed") == "1");
        result.push_back(aa);
    }
    return result;
}

std::vector<Detection> DeviceAgent::parseDetections(const std::string& raw)
{
    const std::string beginTag = "---IPX-BEGIN---";
    const std::string endTag   = "---IPX-END---";

    // Find the LAST complete block (most recent data)
    auto e = raw.rfind(endTag);
    if (e == std::string::npos) return {};
    auto b = raw.rfind(beginTag, e);
    if (b == std::string::npos || e <= b) return {};
    const std::string json = raw.substr(b + beginTag.size(), e - b - beginTag.size());

    int imgW = 1920, imgH = 1080;
    try { imgW = std::stoi(ipxStringValue(json, "ImageWidth")); } catch (...) {}
    try { imgH = std::stoi(ipxStringValue(json, "ImageHeight")); } catch (...) {}
    if (imgW <= 0) imgW = 1920;
    if (imgH <= 0) imgH = 1080;

    // Collect alarmed areas with their polygon points for per-object intersection test.
    struct AlarmZone { std::string name; std::string objectTypes; std::vector<std::pair<float,float>> pts; };
    std::vector<AlarmZone> alarmZones;
    const std::string areasArr = ipxArrayValue(json, "Areas");
    if (!areasArr.empty())
    {
        for (const auto& area : ipxSplitObjects(areasArr))
        {
            if (ipxStringValue(area, "Alarmed") != "1") continue;
            const std::string aname = ipxStringValue(area, "AreaName");
            AlarmZone zone;
            zone.name        = aname.empty() ? "Area" : aname;
            zone.objectTypes = ipxStringValue(area, "ObjectType"); // e.g. "car,motorbike,bus,truck"
            // Parse Points: Point0..PointN each with "x" and "y"
            const std::string ptsKey = "\"Points\"";
            auto pp = area.find(ptsKey);
            if (pp != std::string::npos)
            {
                auto pb = area.find('{', pp + ptsKey.size());
                auto pe = area.rfind('}');
                if (pb != std::string::npos && pe != std::string::npos && pe > pb)
                {
                    const std::string ptsBlock = area.substr(pb, pe - pb + 1);
                    // Each sub-object is a Point
                    for (const auto& pt : ipxSplitObjects(ptsBlock))
                    {
                        try
                        {
                            float px = std::stof(ipxStringValue(pt, "x"));
                            float py = std::stof(ipxStringValue(pt, "y"));
                            zone.pts.push_back({px, py});
                        }
                        catch (...) {}
                    }
                }
            }
            alarmZones.push_back(std::move(zone));
        }
    }

    // Returns true if objType matches the area's ObjectType CSV list (e.g. "car,motorbike,bus").
    auto typeMatchesZone = [](const std::string& objType, const std::string& zoneTypes) -> bool
    {
        if (zoneTypes.empty()) return true; // no filter = all types
        std::size_t start = 0;
        while (start < zoneTypes.size())
        {
            auto end = zoneTypes.find(',', start);
            if (end == std::string::npos) end = zoneTypes.size();
            if (zoneTypes.substr(start, end - start) == objType) return true;
            start = end + 1;
        }
        return false;
    };

    // Point-in-polygon (ray casting) + type check — returns area name only if:
    // 1. object center is inside the alarmed polygon, AND
    // 2. object type matches the area's ObjectType filter.
    auto pointInZone = [&](float cx, float cy, const std::string& objType) -> std::string
    {
        for (const auto& zone : alarmZones)
        {
            if (!typeMatchesZone(objType, zone.objectTypes)) continue;
            const auto& pts = zone.pts;
            if (pts.size() < 3) { return zone.name; } // no polygon = whole frame
            bool inside = false;
            for (std::size_t i = 0, j = pts.size() - 1; i < pts.size(); j = i++)
            {
                const float xi = pts[i].first,  yi = pts[i].second;
                const float xj = pts[j].first,  yj = pts[j].second;
                if (((yi > cy) != (yj > cy)) &&
                    (cx < (xj - xi) * (cy - yi) / (yj - yi) + xi))
                    inside = !inside;
            }
            if (inside) return zone.name;
        }
        return {};
    };

    // Parse DetectedObjects — always, for real-time display
    std::vector<Detection> result;
    const std::string objsArr = ipxArrayValue(json, "DetectedObjects");
    if (objsArr.empty()) return {};

    int objIndex = 0;
    for (const auto& obj : ipxSplitObjects(objsArr))
    {
        const std::string objType = ipxStringValue(obj, "Object");

        const std::string posKey = "\"Position\"";
        auto ppos = obj.find(posKey);
        if (ppos == std::string::npos) { ++objIndex; continue; }
        auto pstart = obj.find('{', ppos + posKey.size());
        auto pend   = obj.find('}', pstart + 1);
        if (pstart == std::string::npos || pend == std::string::npos) { ++objIndex; continue; }
        const std::string posObj = obj.substr(pstart, pend - pstart + 1);

        float left = 0, top = 0, right = 0, bot = 0;
        try { left  = std::stof(ipxStringValue(posObj, "left")); } catch (...) { ++objIndex; continue; }
        try { top   = std::stof(ipxStringValue(posObj, "top"));  } catch (...) { ++objIndex; continue; }
        try { right = std::stof(ipxStringValue(posObj, "right")); } catch (...) { ++objIndex; continue; }
        try { bot   = std::stof(ipxStringValue(posObj, "bot"));   } catch (...) { ++objIndex; continue; }

        const float x = left  / imgW;
        const float y = top   / imgH;
        const float w = (right - left) / imgW;
        const float h = (bot   - top)  / imgH;

        // Use engine-provided object ID for stable tracking across frames.
        // Fall back to grid-cell when ID is absent or -1 (untracked objects).
        const std::string objId = ipxStringValue(obj, "ID");
        std::string trackId;
        if (objId.empty() || objId == "-1")
        {
            const int cellX = (int)((x + w * 0.5f) * 20.0f);
            const int cellY = (int)((y + h * 0.5f) * 20.0f);
            trackId = objType + "_" + std::to_string(cellX) + "_" + std::to_string(cellY);
        }
        else
        {
            trackId = objType + "_" + objId;
        }

        // Test object center (in pixels) against each alarmed zone polygon.
        // Only objects whose type matches the zone's ObjectType filter turn red.
        const float cx = left + (right - left) * 0.5f;
        const float cy = top  + (bot   - top)  * 0.5f;
        const std::string objAreaName = pointInZone(cx, cy, objType);

        // Skip bounding boxes that are unrealistically large (>60% of frame) —
        // these are engine false positives and cause large ghost boxes on screen.
        if (w > 0.60f || h > 0.60f) { ++objIndex; continue; }

        Detection d;
        d.typeId     = ipxTypeToNx(objType);
        d.confidence = objAreaName.empty() ? 0.7f : 1.0f;
        d.areaName   = objAreaName;
        d.trackId    = trackId;
        d.x = x; d.y = y;
        d.w = (w > 0.005f) ? w : 0.005f;
        d.h = (h > 0.005f) ? h : 0.005f;
        result.push_back(d);
        ++objIndex;
    }
    return result;
}

} // namespace ipextreme
} // namespace analytics
} // namespace vms_server_plugins
} // namespace nx
