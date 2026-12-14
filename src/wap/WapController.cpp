#include "WapController.h"

#include "ControlButtonState.h"
#include "HitachiButton.h"
#include "KeySwitchButton.h"
#include "RotateWidget.h"
#include "SlideWidget.h"
#include "TouchablePushButton.h"

#include <QDebug>
#include <QSound>
#include <QTimer>

#include <algorithm>
#include <array>

WapController::WapController(std::shared_ptr<WapConfiguration const> config, QWidget* parent)
    : QMainWindow(parent)
    , m_staticConfig(std::move(config))
{
    initUi();
    initNetwork();

    m_incomingPackageFromSim.resize(1024);
}

void WapController::initUi()
{
    ui.setupUi(this);

    for (auto* button : {ui.BPCS, ui.BPPB, ui.BPVR, ui.BPFA, ui.BPFL, ui.EmergencyStop})
    {
        button->init();
        connect(button, &KeySwitchButton::stateChanged,
            this, &WapController::controllerReportButtonStates);
    }

    for (auto* button : {ui.Sanding, ui.PVEF, ui.Vigilance})
    {
        button->setState(ControlButtonState::Off);

        connect(button, &HitachiButton::stateChanged,
            this, &WapController::controllerReportButtonStates);
    }

    for (auto* switchButton : {ui.Horn, ui.BLKey, ui.Reversor, ui.BLPR, ui.ZPT, ui.BLDJ,
                     ui.BLCP, ui.BLHO})
    {
        switchButton->initFromProperties();
        connect(switchButton, &DeterminateStateSwitchButton::stateChanged,
            this, &WapController::controllerReportButtonStates);
    }

    for (auto* toggle : {ui.ZBAN, ui.ZLC, ui.ZLI, ui.ZLDD, ui.ZLPW, ui.ZLFR, ui.ZPRD, ui.ZTEL})
    {
        connect(toggle, &QPushButton::toggled,
            this, &WapController::controllerReportButtonStates);
    }

    for (auto* needle : {ui.GaugeBCLeft, ui.GaugeBCRight, ui.GaugeMR, ui.GaugeFR,
             ui.GaugeAF, ui.GaugeAFRed, ui.GaugeBP, ui.GaugeUBA})
    {
        needle->initFromProperties();
    }

    for (auto* slide : {ui.GaugeU, ui.GaugeBogie1, ui.GaugeBogie2})
    {
        slide->initFromProperties();
    }

    initInteractiveLevers();
    initSounds();

    connect(ui.HornTop, &TouchablePushButton::pressed, this, [this]
    {
        ui.Horn->setStateNoSignal(static_cast<int>(Wap::HornPosition::Up));
        controllerReportButtonStates();
    });
    connect(ui.HornBottom, &TouchablePushButton::pressed, this, [this]
    {
        ui.Horn->setStateNoSignal(static_cast<int>(Wap::HornPosition::Down));
        controllerReportButtonStates();
    });
    connect(ui.HornTop, &TouchablePushButton::released, this, [this]
    {
        ui.Horn->setStateNoSignal(static_cast<int>(Wap::HornPosition::Off));
        controllerReportButtonStates();
    });
    connect(ui.HornBottom, &TouchablePushButton::released, this, [this]
    {
        ui.Horn->setStateNoSignal(static_cast<int>(Wap::HornPosition::Off));
        controllerReportButtonStates();
    });

    connect(ui.BLKeyLeft, &TouchablePushButton::pressed, this, [this]
    {
        if (ui.BLKey->state() == static_cast<int>(Wap::BLKeyPosition::Off))
        {
            ui.BLKey->setStateNoSignal(static_cast<int>(Wap::BLKeyPosition::C));
        }
        else
        {
            ui.BLKey->setStateNoSignal(static_cast<int>(Wap::BLKeyPosition::Off));
        }
        controllerReportButtonStates();
    });
    connect(ui.BLKeyRight, &TouchablePushButton::pressed, this, [this]
    {
        if (ui.BLKey->state() == static_cast<int>(Wap::BLKeyPosition::Off))
        {
            ui.BLKey->setStateNoSignal(static_cast<int>(Wap::BLKeyPosition::D));
        }
        else
        {
            ui.BLKey->setStateNoSignal(static_cast<int>(Wap::BLKeyPosition::Off));
        }
        controllerReportButtonStates();
    });

    connect(ui.ReversorUp, &TouchablePushButton::pressed, this, [this]
    {
        if (ui.Reversor->state() == static_cast<int>(Wap::ReversorPosition::Neutral))
        {
            ui.Reversor->setStateNoSignal(static_cast<int>(Wap::ReversorPosition::Forward));
        }
        else
        {
            ui.Reversor->setStateNoSignal(static_cast<int>(Wap::ReversorPosition::Neutral));
        }
        controllerReportButtonStates();
    });
    connect(ui.ReversorDown, &TouchablePushButton::pressed, this, [this]
    {
        if (ui.Reversor->state() == static_cast<int>(Wap::ReversorPosition::Neutral))
        {
            ui.Reversor->setStateNoSignal(static_cast<int>(Wap::ReversorPosition::Reverse));
        }
        else
        {
            ui.Reversor->setStateNoSignal(static_cast<int>(Wap::ReversorPosition::Neutral));
        }
        controllerReportButtonStates();
    });

    connect(ui.BLPRSwitchTop, &TouchablePushButton::pressed, this, [this]
    {
        ui.BLPR->tryTransiteToNextState();
    });
    connect(ui.BLPRSwitchBottom, &TouchablePushButton::pressed, this, [this]
    {
        ui.BLPR->tryTransiteToPrevState();
    });

    connect(ui.ZPTSwitchTop, &TouchablePushButton::pressed, this, [this]
    {
        ui.ZPT->setStateNoSignal(static_cast<int>(Wap::ZptPosition::Dn));
        controllerReportButtonStates();
    });
    connect(ui.ZPTSwitchBottom, &TouchablePushButton::pressed, this, [this]
    {
        ui.ZPT->setStateNoSignal(static_cast<int>(Wap::ZptPosition::Up));
        controllerReportButtonStates();
    });
    connect(ui.ZPTSwitchTop, &TouchablePushButton::released, this, [this]
    {
        ui.ZPT->setStateNoSignal(static_cast<int>(Wap::ZptPosition::O));
        controllerReportButtonStates();
    });
    connect(ui.ZPTSwitchBottom, &TouchablePushButton::released, this, [this]
    {
        ui.ZPT->setStateNoSignal(static_cast<int>(Wap::ZptPosition::O));
        controllerReportButtonStates();
    });

    connect(ui.BLDJSwitchTop, &TouchablePushButton::pressed, this, [this]
    {
        ui.BLDJ->setStateNoSignal(static_cast<int>(Wap::BldjPosition::Off));
        controllerReportButtonStates();
    });
    connect(ui.BLDJSwitchBottom, &TouchablePushButton::pressed, this, [this]
    {
        ui.BLDJ->setStateNoSignal(static_cast<int>(Wap::BldjPosition::On));
        controllerReportButtonStates();
    });
    connect(ui.BLDJSwitchTop, &TouchablePushButton::released, this, [this]
    {
        ui.BLDJ->setStateNoSignal(static_cast<int>(Wap::BldjPosition::O));
        controllerReportButtonStates();
    });
    connect(ui.BLDJSwitchBottom, &TouchablePushButton::released, this, [this]
    {
        ui.BLDJ->setStateNoSignal(static_cast<int>(Wap::BldjPosition::O));
        controllerReportButtonStates();
    });

    connect(ui.BLCPSwitchTop, &TouchablePushButton::pressed, this, [this]
    {
        ui.BLCP->tryTransiteToPrevState();
    });
    connect(ui.BLCPSwitchBottom, &TouchablePushButton::pressed, this, [this]
    {
        ui.BLCP->tryTransiteToNextState();
    });

    connect(ui.BLHOSwitchTop, &TouchablePushButton::pressed, this, [this]
    {
        ui.BLHO->setStateNoSignal(static_cast<int>(Wap::BlhoPosition::Off));
        controllerReportButtonStates();
    });
    connect(ui.BLHOSwitchBottom, &TouchablePushButton::pressed, this, [this]
    {
        ui.BLHO->setStateNoSignal(static_cast<int>(Wap::BlhoPosition::On));
        controllerReportButtonStates();
    });
    connect(ui.BLHOSwitchTop, &TouchablePushButton::released, this, [this]
    {
        ui.BLHO->setStateNoSignal(static_cast<int>(Wap::BlhoPosition::O));
        controllerReportButtonStates();
    });
    connect(ui.BLHOSwitchBottom, &TouchablePushButton::released, this, [this]
    {
        ui.BLHO->setStateNoSignal(static_cast<int>(Wap::BlhoPosition::O));
        controllerReportButtonStates();
    });

    if (m_staticConfig->controllerSettings().debug)
    {
        connect(&m_pushTimer, &QTimer::timeout, this, [this]
        {
            controllerReportButtonStates();
        });

        m_pushTimer.setInterval(100);
        m_pushTimer.start();
    }
}

void WapController::initSounds()
{
    static QString const buttonPressSound = QStringLiteral(":/Sounds/ButtonPress.wav");
    static QString const rotarySwitchSound = QStringLiteral(":/Sounds/RotarySwitch.wav");
    static QString const toggleSwitchSound = QStringLiteral(":/Sounds/ToggleSwitch.wav");
    static QString const keyTurnSound = QStringLiteral(":/Sounds/KeyTurn.wav");
    static QString const pedalPressSound = QStringLiteral(":/Sounds/PedalPress.wav");
    static QString const emergencyPressSound = QStringLiteral(":/Sounds/EmergencyPress.wav");

    for (auto* button : {ui.BPCS, ui.BPPB, ui.BPVR, ui.BPFA})
    {
        button->setSoundFileName(buttonPressSound, buttonPressSound);
    }

    ui.BPFL->setSoundFileName(rotarySwitchSound, rotarySwitchSound);
    ui.EmergencyStop->setSoundFileName(emergencyPressSound, emergencyPressSound);
    ui.BLKey->setTransitionSound(keyTurnSound);

    for (auto* button : {ui.Sanding, ui.PVEF, ui.Vigilance})
    {
        button->setProperty("Sound", pedalPressSound);
    }

    for (auto* switchButton : {ui.BLPR, ui.ZPT, ui.BLDJ, ui.BLCP, ui.BLHO})
    {
        switchButton->setTransitionSound(toggleSwitchSound);
    }

    for (auto* toggle : {ui.ZBAN, ui.ZLC, ui.ZLI, ui.ZLDD, ui.ZLPW, ui.ZLFR, ui.ZPRD, ui.ZTEL})
    {
        connect(toggle, &QPushButton::toggled, this, [](bool)
        {
            QSound::play(QStringLiteral(":/Sounds/ToggleSwitch.wav"));
        });
    }
}

void WapController::initInteractiveLevers()
{
    ui.AutoBrake->initFromProperties();
    ui.AutoBrake->setInteractive(true);
    ui.AutoBrake->setRange(0.f, 5.f);
    ui.AutoBrake->setNotches(
        {0.f, 1.f, 2.f, 3.f, 4.f, 5.f},
        {0.f, -20.f, -40.f, -112.f, -133.f, -163.f});
    ui.AutoBrake->setContinuousNotchRange(2.f, 3.f);
    ui.AutoBrake->setTransitionMs(0);
    ui.AutoBrake->setValue(0.f);
    ui.AutoBrake->setTransitionMs(16);
    ui.AutoBrake->ensureRotationBounds();
    connect(ui.AutoBrake, &RotateWidget::valueChanged,
        this, &WapController::controllerReportButtonStates);

    ui.DirectBrake->initFromProperties();
    ui.DirectBrake->setInteractive(true);
    ui.DirectBrake->setRange(0.f, 1.f);
    ui.DirectBrake->setAngleRange(0.f, -150.f);
    ui.DirectBrake->ensureRotationBounds();
    connect(ui.DirectBrake, &RotateWidget::valueChanged,
        this, &WapController::controllerReportButtonStates);

    ui.Controller->initFromProperties();
    ui.Controller->setInteractive(true);
    ui.Controller->setRange(0.f, 6.f);
    ui.Controller->setOffsetRange(80.f, -80.f);
    ui.Controller->setNotches({0.f, 1.f, 2.f, 3.f, 4.f, 5.f, 6.f});
    ui.Controller->setTransitionMs(0);
    ui.Controller->setValue(3.f);
    ui.Controller->setTransitionMs(16);
    ui.Controller->ensureSlideBounds();
    connect(ui.Controller, &SlideWidget::valueChanged, this, [this](float value)
    {
        auto const position = static_cast<Wap::ControllerPosition>(qRound(value));
        if (position == m_varsFromControlPanel.controller)
        {
            return;
        }
        controllerReportButtonStates();
    });
}

void WapController::applyButtonLamp(KeySwitchButton* button, bool lampOn,
    QStringList const& darkOn, QStringList const& darkOff,
    QStringList const& litOn, QStringList const& litOff)
{
    if (button->animationState() != KeySwitchButton::AnimationState::None)
    {
        return;
    }

    button->setActiveAnimationOnList(lampOn ? litOn : darkOn);
    button->setActiveAnimationOffList(lampOn ? litOff : darkOff);
    button->refreshRestingPixmap();
}

void WapController::applyAllButtonLamps()
{
    static QStringList const greenDarkOn  = 
        {":/Buttons/ButtonGreen.png", ":/Buttons/ButtonGreenPressed.png",
            ":/Buttons/ButtonGreen.png"};
    static QStringList const greenDarkOff =
        {":/Buttons/ButtonGreen.png", ":/Buttons/ButtonGreenPressed.png",
            ":/Buttons/ButtonGreen.png"};
    static QStringList const greenLitOn =
        {":/Buttons/ButtonGreenLight.png", ":/Buttons/ButtonGreenLightPressed.png",
            ":/Buttons/ButtonGreenLight.png"};
    static QStringList const greenLitOff =
        {":/Buttons/ButtonGreenLight.png", ":/Buttons/ButtonGreenLightPressed.png",
            ":/Buttons/ButtonGreenLight.png"};

    static QStringList const redDarkOn =
        {":/Buttons/ButtonRed.png", ":/Buttons/ButtonRedPressed.png",
            ":/Buttons/ButtonRed.png"};
    static QStringList const redDarkOff =
        {":/Buttons/ButtonRed.png", ":/Buttons/ButtonRedPressed.png",
            ":/Buttons/ButtonRed.png"};
    static QStringList const redLitOn =
        {":/Buttons/ButtonRedLight.png", ":/Buttons/ButtonRedLightPressed.png",
            ":/Buttons/ButtonRedLight.png"};
    static QStringList const redLitOff =
        {":/Buttons/ButtonRedLight.png", ":/Buttons/ButtonRedLightPressed.png",
            ":/Buttons/ButtonRedLight.png"};

    static QStringList const yellowDarkOn =
        {":/Buttons/ButtonYellow.png", ":/Buttons/ButtonYellowPressed.png",
            ":/Buttons/ButtonYellow.png"};
    static QStringList const yellowDarkOff =
        {":/Buttons/ButtonYellow.png", ":/Buttons/ButtonYellowPressed.png",
            ":/Buttons/ButtonYellow.png"};
    static QStringList const yellowLitOn =
        {":/Buttons/ButtonYellowLight.png", ":/Buttons/ButtonYellowLightPressed.png",
            ":/Buttons/ButtonYellowLight.png"};
    static QStringList const yellowLitOff =
        {":/Buttons/ButtonYellowLight.png", ":/Buttons/ButtonYellowLightPressed.png",
            ":/Buttons/ButtonYellowLight.png"};

    static QStringList const flDarkOn  =
        {":/Switches/SwitchYellowLeft.png", ":/Switches/SwitchYellowRight.png"};
    static QStringList const flDarkOff =
        {":/Switches/SwitchYellowRight.png", ":/Switches/SwitchYellowLeft.png"};
    static QStringList const flLitOn =
        {":/Switches/SwitchYellowLightLeft.png", ":/Switches/SwitchYellowLightRight.png"};
    static QStringList const flLitOff =
        {":/Switches/SwitchYellowLightRight.png", ":/Switches/SwitchYellowLightLeft.png"};

    applyButtonLamp(ui.BPCS, m_varsToControlPanel.bpcsLamp,
        greenDarkOn,  greenDarkOff,  greenLitOn,  greenLitOff);
    applyButtonLamp(ui.BPPB, m_varsToControlPanel.bppbLamp,
        redDarkOn, redDarkOff, redLitOn, redLitOff);
    applyButtonLamp(ui.BPVR, m_varsToControlPanel.bpvrLamp,
        yellowDarkOn, yellowDarkOff, yellowLitOn, yellowLitOff);
    applyButtonLamp(ui.BPFA, m_varsToControlPanel.bpfaLamp,
        yellowDarkOn, yellowDarkOff, yellowLitOn, yellowLitOff);
    applyButtonLamp(ui.BPFL, m_varsToControlPanel.bpflLamp,
        flDarkOn, flDarkOff, flLitOn, flLitOff);
}

void WapController::initNetwork()
{
    auto const& ctrlSettings = m_staticConfig->controllerSettings();
    quint16 const port = ctrlSettings.trainSimAddress.localPort;
    bool status = m_simSocket.bind(port, QUdpSocket::ShareAddress);

    if (!status)
    {
        SMC_LOG_CRITICAL("[WapController] Failed to bind the socket to port {0}"
            " - {1}", std::to_string(port), m_simSocket.errorString())
        return;
    }

    connect(&m_simSocket, &QUdpSocket::readyRead,
        this, &WapController::controllerProcessPendingDatagrams);
}

void WapController::controllerProcessPendingDatagrams()
{
    while (m_simSocket.hasPendingDatagrams())
    {
        qint64 const actuallyRead = m_simSocket
            .readDatagram(m_incomingPackageFromSim.data(), m_incomingPackageFromSim.size());

        if (actuallyRead == -1)
        {
            SMC_LOG_WARN("[WapController] readDatagram error: {0}", m_simSocket.errorString());
            continue;
        }
        if (actuallyRead < static_cast<qint64>(sizeof(m_varsToControlPanel)))
        {
            SMC_LOG_WARN("[WapController] Received undersized packet."
                "Expected at least {0} bytes, got {1}", sizeof(m_varsToControlPanel), actuallyRead);
            continue;
        }

        auto const* source =
            reinterpret_cast<packet_io::Packet::value_type*>(m_incomingPackageFromSim.data());

        auto* const dest =
            reinterpret_cast<packet_io::Packet::value_type*>(&m_varsToControlPanel);

        std::copy(source, source + sizeof(m_varsToControlPanel), dest);

        ui.LSDJ->setChecked(m_varsToControlPanel.lsdj);
        ui.LSAF->setChecked(m_varsToControlPanel.lsaf);
        ui.LSHO->setChecked(m_varsToControlPanel.lsho);
        ui.LSP->setChecked(m_varsToControlPanel.lsp);
        ui.LSCE->setChecked(m_varsToControlPanel.lsce);
        ui.LSVW->setChecked(m_varsToControlPanel.lsvw);
        ui.LSFI->setChecked(m_varsToControlPanel.lsfi);

        applyAllButtonLamps();

        ui.GaugeBCLeft->setValue(m_varsToControlPanel.bcLeft);
        ui.GaugeBCRight->setValue(m_varsToControlPanel.bcRight);
        ui.GaugeMR->setValue(m_varsToControlPanel.mr);
        ui.GaugeFR->setValue(m_varsToControlPanel.fr);
        ui.GaugeU->setValue(m_varsToControlPanel.u);
        ui.GaugeBogie1->setValue(m_varsToControlPanel.bogie1);
        ui.GaugeBogie2->setValue(m_varsToControlPanel.bogie2);
        ui.GaugeAF->setValue(m_varsToControlPanel.af);
        ui.GaugeAFRed->setValue(m_varsToControlPanel.af);
        ui.GaugeBP->setValue(m_varsToControlPanel.bp);
        ui.GaugeUBA->setValue(m_varsToControlPanel.uba);
    }
}

void WapController::applyAutoBrakeFromLever()
{
    float const autoBrakeValue = ui.AutoBrake->value();
    if (autoBrakeValue > 2.f && autoBrakeValue < 3.f)
    {
        m_varsFromControlPanel.autoBrake = Wap::AutoBrakePosition::InitApp;
    }
    else
    {
        m_varsFromControlPanel.autoBrake =
            static_cast<Wap::AutoBrakePosition>(qRound(autoBrakeValue));
    }

    if (autoBrakeValue >= 2.f && autoBrakeValue <= 3.f)
    {
        m_varsFromControlPanel.autoBrakeService = (autoBrakeValue - 2.f) / (3.f - 2.f);
    }
    else
    {
        m_varsFromControlPanel.autoBrakeService = 0.f;
    }
}

void WapController::controllerReportButtonStates()
{
    m_varsFromControlPanel.sanding = pressedState(ui.Sanding->state());
    m_varsFromControlPanel.pvef = pressedState(ui.PVEF->state());
    m_varsFromControlPanel.vigilance = pressedState(ui.Vigilance->state());
    m_varsFromControlPanel.emergencyStop = onState(ui.EmergencyStop->state());

    m_varsFromControlPanel.bpcs = onState(ui.BPCS->state());
    m_varsFromControlPanel.bppb = onState(ui.BPPB->state());
    m_varsFromControlPanel.bpvr = onState(ui.BPVR->state());
    m_varsFromControlPanel.bpfa = onState(ui.BPFA->state());
    m_varsFromControlPanel.bpfl = onState(ui.BPFL->state());

    m_varsFromControlPanel.horn = static_cast<Wap::HornPosition>(ui.Horn->state());
    m_varsFromControlPanel.blKey = static_cast<Wap::BLKeyPosition>(ui.BLKey->state());
    m_varsFromControlPanel.reversor = static_cast<Wap::ReversorPosition>(ui.Reversor->state());

    applyAutoBrakeFromLever();

    m_varsFromControlPanel.directBrake = ui.DirectBrake->value();
    m_varsFromControlPanel.controller =
        static_cast<Wap::ControllerPosition>(qRound(ui.Controller->value()));

    m_varsFromControlPanel.zban = ui.ZBAN->isChecked();
    m_varsFromControlPanel.zlc = ui.ZLC->isChecked();
    m_varsFromControlPanel.zli = ui.ZLI->isChecked();
    m_varsFromControlPanel.zldd = ui.ZLDD->isChecked();
    m_varsFromControlPanel.zlpw = ui.ZLPW->isChecked();
    m_varsFromControlPanel.zlfr = ui.ZLFR->isChecked();
    m_varsFromControlPanel.zprd = ui.ZPRD->isChecked();
    m_varsFromControlPanel.ztel = ui.ZTEL->isChecked();

    m_varsFromControlPanel.blpr = static_cast<Wap::BlprPosition>(ui.BLPR->state());
    m_varsFromControlPanel.zpt = static_cast<Wap::ZptPosition>(ui.ZPT->state());
    m_varsFromControlPanel.bldj = static_cast<Wap::BldjPosition>(ui.BLDJ->state());
    m_varsFromControlPanel.blcp = static_cast<Wap::BlcpPosition>(ui.BLCP->state());
    m_varsFromControlPanel.blho = static_cast<Wap::BlhoPosition>(ui.BLHO->state());

    QByteArray const packet{
        reinterpret_cast<char const*>(&m_varsFromControlPanel),
        sizeof(decltype(m_varsFromControlPanel))};

    auto const& addr = m_staticConfig->controllerSettings().trainSimAddress;

    qint64 const bytesWritten = m_simSocket.writeDatagram(packet, addr.address, addr.remotePort);

    if (bytesWritten == -1)
    {
        qWarning() << "[WapController] Failed to write datagram to Sim:" << m_simSocket.errorString();
    }
    else if (bytesWritten != packet.size())
    {
        qWarning() << "[WapController] Incomplete write. Tried to send" << packet.size()
                   << "bytes, but only sent" << bytesWritten;
    }
}
