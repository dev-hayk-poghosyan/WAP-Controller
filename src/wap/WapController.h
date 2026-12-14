#pragma once

#include "ui_WapController.h"
#include "WapConfiguration.h"

#include "neokon-shared/TrainControls/Wap/WapVarsToVirtualControlViewer.h"
#include "Logger.h"

#include <QMainWindow>
#include <QStringList>
#include <QTimer>
#include <QUdpSocket>

#include <memory>

class KeySwitchButton;

class WapController : public QMainWindow
{
    Q_OBJECT
public:
    WapController(std::shared_ptr<WapConfiguration const> config,
        QWidget* parent = nullptr);

private:
    void initUi();
    void initNetwork();

    void initSounds();
    void initInteractiveLevers();
    void applyButtonLamp(KeySwitchButton* button, bool lampOn,
        QStringList const& darkOn, QStringList const& darkOff,
        QStringList const& litOn, QStringList const& litOff);

    void applyAllButtonLamps();

    void controllerProcessPendingDatagrams();
    void controllerReportButtonStates();
    void applyAutoBrakeFromLever();

    Ui::WapController ui;
    std::shared_ptr<WapConfiguration const> m_staticConfig;

    QUdpSocket m_simSocket;
    QByteArray m_incomingPackageFromSim;
    Wap::DataToDesk m_varsToControlPanel;
    Wap::Controls m_varsFromControlPanel;

    QTimer m_pushTimer;
};
