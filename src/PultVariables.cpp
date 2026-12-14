#include "PultVariables.h"
#include "PultBytesMapping.h"
#include "neokon-shared/TrainControls/ControlPanelSerialization.h"


bool
VarsFromPult::deserialize(const char* data, size_t size, int version, const PultByteMapping& mapper)
{
    if (version == 1)
    {
        char* map = reinterpret_cast<char*>(this);
        std::copy(data, data + std::min(size, sizeof(VarsFromPult)), map);

        return true;
    }
    if (version == 2)
    {
        using namespace packet_io;

        constexpr int maxIndex = 24;
        if (size < static_cast<size_t>(maxIndex + 1))
            return false;

        const auto udata = reinterpret_cast<const uint8_t*>(data);

        auto getByte = [&mapper](uint8_t hardcodedByte) -> uint8_t {
            return mapper.valid() ? mapper.fromHardwareByte(hardcodedByte) : hardcodedByte;
        };

        selector = parseU8(udata, getByte(0));
        masterkey = parseU8(udata, getByte(1));
        controller = parseU8(udata, getByte(2));

        hillButton = parseU8(udata, getByte(3));
        bigPedal = parseU8(udata, getByte(4));
        smallPedal = parseU8(udata, getByte(5));

        leftSignal = parseU8(udata, getByte(6));
        doorRelease1Left = parseU8(udata, getByte(7));
        doorRelease2Left = parseU8(udata, getByte(8));
        doorCloseInterlockLeft = parseU8(udata, getByte(9));

        dra = parseU8(udata, getByte(10));
        signalHigh = parseU8(udata, getByte(11));
        signalLow = parseU8(udata, getByte(12));

        rightSignal = parseU8(udata, getByte(13));
        doorRelease1Right = parseU8(udata, getByte(14));
        doorRelease2Right = parseU8(udata, getByte(15));
        doorCloseInterlockRight = parseU8(udata, getByte(16));

        awsAck = parseU8(udata, getByte(17));
        spad = parseU8(udata, getByte(18));
        overSpeed = parseU8(udata, getByte(19));
        trainStopOverride = parseU8(udata, getByte(20));
        brakeRelease = parseU8(udata, getByte(21));
        aws = parseU8(udata, getByte(22));
        emergencyBrake = parseU8(udata, getByte(23));
        faultAck = parseU8(udata, getByte(24));

        return true;
    }

    return false;
}

QByteArray
VarsToPult::serialize(int version, const PultByteMapping& mapper) const
{
     if (version == 1)
     {
         QByteArray message(sizeof(VarsToPult), char(0));
         const char* const buffer = reinterpret_cast<const char*>(this);
         std::copy(buffer, buffer + sizeof(VarsToPult), message.data());

         return message;
     }
     if (version == 2)
     {
         using namespace packet_io;

         auto getByte = [&mapper](uint8_t hardcodedByte) -> uint8_t {
             return mapper.valid() ? mapper.toHardwareByte(hardcodedByte) : hardcodedByte;
         };

         constexpr int maxIndex = 14;
         QByteArray message(maxIndex + 1, char(0));
         const auto data = reinterpret_cast<uint8_t*>(message.data());

         writeU8(data, getByte(0), doorRelease1Left);
         writeU8(data, getByte(1), doorRelease2Left);
         writeU8(data, getByte(2), doorCloseInterlockL);
         writeU8(data, getByte(3), dra);
         writeU8(data, getByte(4), lineVolt);
         writeU8(data, getByte(5), vcb);
         writeU8(data, getByte(6), doorRelease1Right);
         writeU8(data, getByte(7), doorRelease2Right);
         writeU8(data, getByte(8), doorCloseInterlockRight);
         writeU8(data, getByte(9), spad);
         writeU8(data, getByte(10), overSpeed);
         writeU8(data, getByte(11), tempIsolation);
         writeU8(data, getByte(12), stopOverride);
         writeU8(data, getByte(13), aws);
         writeU8(data, getByte(14), faultAck);

         return message;
     }

    return QByteArray();
}
