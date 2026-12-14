#include "WapConfiguration.h"

#include "XmlIO.h"
#include <pugixml.hpp>


WapConfiguration::WapConfiguration(pugi::xml_node rootNode)
{
    auto const& panelsNode = rootNode.child("Panels");
    m_controllerSettings = readControllerSettings(rootNode.child("Controller"));
}

WapConfiguration::ControllerSettings const&
WapConfiguration::controllerSettings() const
{
    return m_controllerSettings;
}

WapConfiguration::ControllerSettings
WapConfiguration::readControllerSettings(pugi::xml_node const& node) const
{
    auto readNetworkAddress = [](pugi::xml_node node)
    {
        WapConfiguration::NetworkAddress address;
        address.address = QHostAddress(node.attribute("ip").as_string());
        address.remotePort = node.attribute("send_port").as_uint();
        address.localPort = node.attribute("bind_port").as_uint();
        return address;
    };

    auto geometryNode = node.child("Geometry");
    auto netNode = node.child("Network");

    ControllerSettings settings;
    settings.position = QPoint{ geometryNode.attribute("left").as_int(0),
            geometryNode.attribute("top").as_int(0) };
    settings.transitionMs = node.child("TransitionMs").text().as_int(0);
    settings.debug = node.child("Debug").text().as_bool();
    settings.topMost = node.child("TopMost").text().as_bool();
    settings.trainSimAddress = readNetworkAddress(netNode.child("TrainSim"));

    return settings;
}

std::shared_ptr<WapConfiguration const>
loadWapConfiguration(QString const& xmlFilePath)
{
    qDebug() << "Loading a config file from" << xmlFilePath;

    pugi::xml_document doc = XmlIO::loadXML(xmlFilePath);
    std::shared_ptr<WapConfiguration const> result;

    return std::make_shared<WapConfiguration const>(doc.first_child());
}
