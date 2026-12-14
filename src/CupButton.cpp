#include "CupButton.h"
#include "TouchablePushButton.h"
#include <QSound>
#include <QVariant>
#include <QDebug>

const char* const CupButton::m_cupGeometryProperty = "CupGeometry";
const char* const CupButton::m_cupGeometryProperty2 = "Cup2Geometry";
const char* const CupButton::m_controlGeometryProperty = "ControlButtonGeometry";
const char* const CupButton::m_cupClosedOffProperty = "CupClosedOff";
const char* const CupButton::m_cupClosedOnProperty = "CupClosedOn";

CupButton::CupButton(QWidget* parent)
    : QFrame(parent)
{
}

void CupButton::init()
{
    const QRect cupCloserRect = property(m_cupGeometryProperty).toRect();
    const QRect cupOpenerRect = property(m_cupGeometryProperty2).toRect();
    const QRect controlRect = property(m_controlGeometryProperty).toRect();
    
    auto cupCloserButton = new QPushButton(this);
    cupCloserButton->setGeometry(cupCloserRect);
    cupCloserButton->setCheckable(true);
    cupCloserButton->setChecked(true);
    cupCloserButton->setAutoExclusive(true);

    m_cupOpener = new QPushButton(this);
    m_cupOpener->setGeometry(cupOpenerRect);
    m_cupOpener->setCheckable(true);
    m_cupOpener->setAutoExclusive(true);

    auto controlButton = new TouchablePushButton(this);
    controlButton->setGeometry(controlRect);
    setStateInternal(ControlButtonState::Off);

    connect(m_cupOpener, &QPushButton::toggled, [this](bool opened)
    {
        if (!opened)
            return;

        setPixmap(m_state == ControlButtonState::Off
            ? property(controlButtonStateToString(ControlButtonState::Off).c_str()).toString()
            : property(controlButtonStateToString(ControlButtonState::On).c_str()).toString());
    });

    connect(cupCloserButton, &QPushButton::toggled, this, [this, cupCloserButton](bool opened)
    {
        if (!opened)
            return;

        setPixmap(m_state == ControlButtonState::Off
                ? property(m_cupClosedOffProperty).toString()
                : property(m_cupClosedOnProperty).toString());
    });

    connect(controlButton, &TouchablePushButton::pressed, this, [this]
    {
        if (!m_cupOpener->isChecked())
        {
            m_cupOpener->setChecked(true);
        }

        if (m_state == ControlButtonState::Off)
        {
            setStateInternal(ControlButtonState::PressedOff);
        }
        else if (m_state == ControlButtonState::On)
        {
            setStateInternal(ControlButtonState::PressedOn);
        }
    });
    connect(controlButton, &TouchablePushButton::released, this, [this]
    {
        if (!m_cupOpener->isChecked())
        {
            m_cupOpener->setChecked(true);
            return;
        }

        if (m_state == ControlButtonState::PressedOff)
        {
            setStateInternal(ControlButtonState::Off);
        }
        else if (m_state == ControlButtonState::PressedOn)
        {
            setStateInternal(ControlButtonState::On);
        }
    });
}

void CupButton::setLampState(bool on)
{
    bool const pressed =
        (m_state == ControlButtonState::PressedOff) ||
        (m_state == ControlButtonState::PressedOn);

    const auto newState = on
        ? (pressed ? ControlButtonState::PressedOn : ControlButtonState::On)
        : (pressed ? ControlButtonState::PressedOff : ControlButtonState::Off);

    blockSignals(true);
    setStateInternal(newState);
    blockSignals(false);
}

void CupButton::setPressed(bool pressed)
{
    blockSignals(true);

    setStateInternal(pressed
        ? (m_state == ControlButtonState::On ? ControlButtonState::PressedOn : ControlButtonState::PressedOff)
        : (m_state == ControlButtonState::PressedOn ? ControlButtonState::On : ControlButtonState::Off)
    );

    blockSignals(false);
}

ControlButtonState CupButton::state() const
{
    return m_state;
}

void CupButton::setPixmap(QString const& pxUrl)
{
    static const auto templateStr =
        QStringLiteral(".CupButton{border-image: url(\"%1\") 0 0 0 0 no-repeat no-repeat;}");

    setStyleSheet(templateStr.arg(pxUrl));
}

void CupButton::setSilent(bool silent)
{
    m_silent = silent;
}

void CupButton::setStateInternal(ControlButtonState state)
{
    if (state == m_state)
    {
        return;
    }

    const std::string stateStr = controlButtonStateToString(state);
    const QVariant iconFileNameVariant = property(stateStr.c_str());
    QString px = iconFileNameVariant.toString();
    if (!m_cupOpener->isChecked() && state == ControlButtonState::On)
    {
        px = property(m_cupClosedOnProperty).toString();
    }
    if (!m_cupOpener->isChecked() && state == ControlButtonState::Off)
    {
        px = property(m_cupClosedOffProperty).toString();
    }

    setPixmap(px);
    m_state = state;

    if (m_state == ControlButtonState::PressedOff || m_state == ControlButtonState::PressedOn)
    {
        if (!m_silent)
        {
            const QVariant soundPlayData = property("Sound");
            const QString sound = soundPlayData.isNull()
                ? QStringLiteral(":/sounds/ButtonPult_Press.wav")
                : soundPlayData.toString();

            QSound::play(sound);
        }
    }

    emit stateChanged(m_state);
}
