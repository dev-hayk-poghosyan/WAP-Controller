#include "PultBytesMapping.h"

#include <QDebug>

#include <pugixml.hpp>

PultByteMapping::PultByteMapping()
    : m_fileLoaded(false)
{
}

void PultByteMapping::loadFromXml(const QString& xmlPath)
{
    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_file(xmlPath.toStdString().c_str());
    
    if (!result)
    {
        qDebug() << "Failed to load PultDataMap from XML file: " << xmlPath;
        m_fileLoaded = false;
    }
    
    pugi::xml_node fromPultNode = doc.select_node("/Config/Controller/PultDataMap/FromPult").node();
    if (fromPultNode)
    {
        for (pugi::xml_node dataMap : fromPultNode.children("DataMap"))
        {
            uint8_t fromByte = dataMap.attribute("from_byte").as_uint();
            uint8_t toByte = dataMap.attribute("to_byte").as_uint();
            
            fromPultMapping[toByte] = fromByte;
        }
    }
    
    pugi::xml_node toPultNode = doc.select_node("/Config/Controller/PultDataMap/ToPult").node();
    if (toPultNode)
    {
        for (pugi::xml_node dataMap : toPultNode.children("DataMap"))
        {
            uint8_t fromByte = dataMap.attribute("from_byte").as_uint();
            uint8_t toByte = dataMap.attribute("to_byte").as_uint();
            
            toPultMapping[fromByte] = toByte;
        }
    }
    
    m_fileLoaded = true;
}

uint8_t PultByteMapping::fromHardwareByte(uint8_t fromHardwareByte) const
{
    auto it = fromPultMapping.find(fromHardwareByte);
    if (it != fromPultMapping.end())
    {
        return it->second;
    }

    return fromHardwareByte;
}

uint8_t PultByteMapping::toHardwareByte(uint8_t fromSoftwareByte) const
{
    auto it = toPultMapping.find(fromSoftwareByte);
    if (it != toPultMapping.end())
    {
        return it->second;
    }

    return fromSoftwareByte;
}

