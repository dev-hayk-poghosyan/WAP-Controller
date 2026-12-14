#include "ControllerDatagramConverter.h"

ControllerDatagramConverter::ControllerDatagramConverter(
    std::unordered_map<int, int> deviceBytesTranslateTable)
    : m_datagramByteMap(std::move(deviceBytesTranslateTable))
{
}

void
ControllerDatagramConverter::addFromTo(uint8_t fromPos, uint8_t toPos)
{
    m_datagramByteMap.try_emplace(fromPos, toPos);
    qWarning("Convert Map from %d to %d", fromPos, toPos);
}

QByteArray
ControllerDatagramConverter::convertData(const QByteArray& dataIn)
{
    QByteArray result = dataIn;

    for (const auto& [from, to] : m_datagramByteMap)
    {
        if (from < dataIn.size() && to < result.size())
        {
            const char tmp = result[to];
            result[to] = result[from];
            result[from] = tmp;
        }
        else
        {
            qWarning("Index out of range [%d or %d]", from, to);
        }
    }

    return result;
}
