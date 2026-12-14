#pragma once

#include <QString>

#include <cstdint>
#include <unordered_map>

class PultByteMapping
{
public:
    PultByteMapping();
    
    void loadFromXml(const QString& xmlPath);
    bool valid() const { return m_fileLoaded; }

    uint8_t fromHardwareByte(uint8_t hardwareByte) const;
    uint8_t toHardwareByte(uint8_t projectByte) const;

private:
    bool m_fileLoaded;
    std::unordered_map<uint8_t, uint8_t> fromPultMapping;
    std::unordered_map<uint8_t, uint8_t> toPultMapping;
};
