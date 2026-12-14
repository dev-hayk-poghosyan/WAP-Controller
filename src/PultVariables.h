#pragma once

#include <QByteArray>

class PultByteMapping;

#pragma pack(push, 1)
struct VarsFromPult
{
    unsigned char selector = 0;
    unsigned char masterkey = 0;
    unsigned char controller = 0;

    bool hillButton = false;
    bool bigPedal = false;
    bool smallPedal = false;
    bool leftSignal = false;
    bool doorRelease1Left = false;
    bool doorRelease2Left = false;
    bool doorCloseInterlockLeft = false;
    bool dra = false;
    bool signalHigh = false;
    bool signalLow = false;
    bool awsAck = false;
    bool rightSignal = false;
    bool doorRelease1Right = false;
    bool doorRelease2Right = false;
    bool doorCloseInterlockRight = false;
    bool spad = false;
    bool overSpeed = false;
    bool tempIsolation = false;
    bool brakeRelease = false;
    bool aws = false;
    bool emergencyBrake = false;
    bool trainStopOverride = false;
    bool faultAck = false;

    bool deserialize(const char* data, size_t size, int version, const PultByteMapping& mapper);
};

struct VarsToPult
{
    bool doorRelease1Left = false;
    bool doorRelease2Left = false;
    bool doorCloseInterlockL = false;
    bool dra = false;
    bool lineVolt = false;
    bool vcb = false;
    bool doorRelease1Right = false;
    bool doorRelease2Right = false;
    bool doorCloseInterlockRight = false;
    bool spad = false;
    bool overSpeed = false;
    bool stopOverride = false;
    bool tempIsolation = false;
    bool brakeRelease = false;
    bool aws = false;
    bool faultAck = false;
    bool reserved = false;

    QByteArray serialize(int version, const PultByteMapping& mapper) const;
};
#pragma pack(pop)
