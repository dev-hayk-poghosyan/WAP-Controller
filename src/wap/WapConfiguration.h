#pragma once

#include "neokon-shared/TrainControls/Wap/WapVarsToVirtualControlViewer.h"

#include <pugixml.hpp>

#include <QHostAddress>
#include <QString>

#include <memory>
#include <string>

class WapConfiguration
{
public:
    struct WindowSettings
    {
        QPoint position{ 0, 0 };
        int transitionMs = 50;
        bool debug = false;
        bool topMost = false;
        std::string bindAddress;
    };

    struct NetworkAddress
    {
        QHostAddress address;
        unsigned short remotePort{};
        unsigned short localPort{};
    };

    struct ControllerSettings : public WindowSettings
    {
        NetworkAddress trainSimAddress;
    };

    /**
     * @throw std::exception If anything goes wrong.
     */
    explicit WapConfiguration(pugi::xml_node rootNode);

    ControllerSettings const& controllerSettings() const;

private:
    ControllerSettings readControllerSettings(pugi::xml_node const& node) const;

    ControllerSettings m_controllerSettings;
};

/**
 * Reads static configuration from an XML file.
 *
 * @throw std::exception If anything goes wrong.
 */
std::shared_ptr<WapConfiguration const> loadWapConfiguration(QString const& xmlFilePath);
