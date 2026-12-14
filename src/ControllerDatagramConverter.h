#pragma once

#include "RadioCommButton.h"
#include <array>
#include <QDebug>

/**
 * Bytes from the hardware may be different from a various firmwares.
 * This converts bytes according given table.
 */
class ControllerDatagramConverter
{
public:
    ControllerDatagramConverter(
        std::unordered_map<int, int> deviceBytesTranslateTable);
    /**
     * Byte at @p fromPos will be placed @p toPos.
     */
    void addFromTo(uint8_t fromPos, uint8_t toPos);

    QByteArray convertData(const QByteArray& dataIn);

private:
    std::unordered_map<int, int> m_datagramByteMap;
};
