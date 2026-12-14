#pragma once

#include "neokon-shared/TrainControls/ControlPanelSerialization.h"

#include <cstdint>

namespace Wap
{

enum class ReversorPosition : uint8_t
{
    Neutral = 0,
    Forward = 1,
    Reverse = 2,
};


enum class HornPosition : uint8_t
{
    Off = 0,
    Up = 1,
    Down = 2,
};

enum class BLKeyPosition : uint8_t
{
    Off = 0,
    C = 1,
    D = 2,
};

enum class BlprPosition : uint8_t
{
    F = 0,
    Off = 1,
    R = 2,
};

enum class ZptPosition : uint8_t
{
    Dn = 0,
    O = 1,
    Up = 2,
};

enum class BldjPosition : uint8_t
{
    Off = 0,
    O = 1,
    On = 2,
};

enum class BlcpPosition : uint8_t
{
    Off = 0,
    Auto = 1,
    Main = 2,
};

enum class BlhoPosition : uint8_t
{
    Off = 0,
    O = 1,
    On = 2,
};

enum class AutoBrakePosition : uint8_t
{
    Release = 0,
    Run = 1,
    InitApp = 2,
    FullService = 3,
    Emergency = 4,
    Neutral = 5,
};

enum class ControllerPosition : uint8_t
{
    BeMax = 0,
    DownTwoThird = 1,
    DownOneThird = 2,
    Zero = 3,
    UpOneThird = 4,
    UpTwoThird = 5,
    TeMax = 6,
};

#pragma pack(push, 1)
struct Controls
{
    // Hitachi / key push controls
    bool sanding = false;
    bool pvef = false;
    bool vigilance = false;
    bool emergencyStop = false;

    // Key switches
    bool bpcs = false;
    bool bppb = false;
    bool bpvr = false;
    bool bpfa = false;
    bool bpfl = false;

    // Multi-position
    HornPosition horn = HornPosition::Off;
    BLKeyPosition blKey = BLKeyPosition::Off;
    ReversorPosition reversor = ReversorPosition::Neutral;

    // Levers
    AutoBrakePosition autoBrake = AutoBrakePosition::Release;
    // 0..1 between InitApp and FullService (0 elsewhere)
    float autoBrakeService = 0.f;
    float directBrake = 0.f;
    ControllerPosition controller = ControllerPosition::Zero;

    // 2-pos switches
    bool zban = false;
    bool zlc = false;
    bool zli = false;
    bool zldd = false;
    bool zlpw = false;
    bool zlfr = false;
    bool ztel = false;
     // false = Full, true = Dim
    bool zprd = false;

    // 3-pos switches
    BlprPosition blpr = BlprPosition::Off;
    ZptPosition zpt = ZptPosition::O;
    BldjPosition bldj = BldjPosition::O;
    BlcpPosition blcp = BlcpPosition::Auto;
    BlhoPosition blho = BlhoPosition::O;
};

struct DataToDesk
{
    // Indicator lamps
    bool lsdj = false;
    bool lsaf = false;
    bool lsho = false;
    bool lsp = false;
    bool lsce = false;
    bool lsvw = false;
    bool lsfi = false;

    // Button illumination (sim → desk)
    bool bpcsLamp = false;
    bool bppbLamp = false;
    bool bpvrLamp = false;
    bool bpfaLamp = false;
    bool bpflLamp = false;

    // Gauges (sim → needles)
    float bcLeft = 0.f;
    float bcRight = 0.f;
    float mr = 0.f;
    float fr = 0.f;
    float u = 0.f;
    float bogie1 = 0.f;
    float bogie2 = 0.f;
    float af = 0.f;
    float bp = 0.f;
    float uba = 0.f;
};

struct VirtualViewerIncomingVars
{
    DataToDesk todesk;
    Controls controls;

    packet_io::Packet serialize() const;
    bool deserialize(const packet_io::Packet& packet);
};
#pragma pack(pop)

static_assert(sizeof(Controls) == 35);
static_assert(sizeof(DataToDesk) == 52);
static_assert(sizeof(VirtualViewerIncomingVars) == sizeof(Controls) + sizeof(DataToDesk));

} // namespace Wap
