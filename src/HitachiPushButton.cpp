#include <QDebug>
#include <QVariant>

#include "HitachiPushButton.h"

HitachiPushButton::HitachiPushButton(QWidget *parent) : QPushButton(parent)
{
    m_controlButton = new QPushButton(this);
    m_controlButton->setEnabled(false);
    m_controlButton->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_controlButton->setFocusPolicy(Qt::NoFocus);
    m_controlButton->setFlat(true);
    m_controlButton->setStyleSheet(QStringLiteral("background: transparent; border: none;"));

    setAttribute(Qt::WA_AcceptTouchEvents, true);
    setAttribute(Qt::WA_TouchPadAcceptSingleTouchEvents, true);
}

void HitachiPushButton::setState(ControlButtonState state)
{
    if (m_state == state)
    {
        return;
    }
    if (!m_initialGeometryCaptured)
    {
        m_initialGeometry = geometry();
        m_initialGeometryCaptured = true;
    }
    const std::string stateStr = controlButtonStateToString(state);
    const QVariant iconFileNameVariant = property(stateStr.c_str());
    const QVariant iconControlRectVariant = property("ctrlRect");

    if (iconFileNameVariant.isNull())
    {
        qWarning() << objectName()
                   << ": failed to get property icon:" << QString::fromStdString(stateStr);
        return;
    }

    setIcon(QPixmap(iconFileNameVariant.toString()));
    setIconSize(m_initialGeometryCaptured ? m_initialGeometry.size() : size());
    m_state = state;

    if (!iconControlRectVariant.isNull())
    {
        setControlButtonGeometry(iconControlRectVariant.toRect());
    }

    emit stateChanged(m_state);
}

void HitachiPushButton::setControlButtonGeometry(const QRect &rect)
{
    m_lastControlRect = rect;
    ensureHitArea();
    m_controlButton->setGeometry(rect.translated(m_childOffset));
}

void HitachiPushButton::setLampState(bool on)
{
    blockSignals(true);
    if (m_state == ControlButtonState::On || m_state == ControlButtonState::Off)
    {
        setState(on ? ControlButtonState::On : ControlButtonState::Off);
    }
    else if (m_state == ControlButtonState::PressedOn || m_state == ControlButtonState::PressedOff)
    {
        setState(on ? ControlButtonState::PressedOn : ControlButtonState::PressedOff);
    }
    blockSignals(false);
}

ControlButtonState HitachiPushButton::state() const
{
    return m_state;
}

void HitachiPushButton::mousePressEvent(QMouseEvent *event)
{
    QPushButton::mousePressEvent(event);

    if (m_state == ControlButtonState::Off)
    {
        setState(ControlButtonState::PressedOff);
    }
    else if (m_state == ControlButtonState::On)
    {
        setState(ControlButtonState::PressedOn);
    }
    else if (m_state == ControlButtonState::PressedOff)
    {
        setState(ControlButtonState::Off);
    }
    else if (m_state == ControlButtonState::PressedOn)
    {
        setState(ControlButtonState::On);
    }
}

void HitachiPushButton::mouseReleaseEvent(QMouseEvent *event)
{
    QPushButton::mouseReleaseEvent(event);
}

void HitachiPushButton::ensureHitArea()
{
    if (!m_initialGeometryCaptured)
    {
        m_initialGeometry = geometry();
        m_initialGeometryCaptured = true;
    }

    QRect visualRect(QPoint(0, 0), m_initialGeometry.size());
    QRect desiredRect = visualRect;
    if (m_lastControlRect.isValid())
    {
        desiredRect = desiredRect.united(m_lastControlRect);
    }

    QSize newSize = desiredRect.size();

    QRect currentGeom = geometry();
    if (currentGeom.size() == newSize)
    {
        m_childOffset = m_initialGeometry.topLeft() - currentGeom.topLeft();
        return;
    }

    QRect newGeom(QPoint(0, 0), newSize);
    newGeom.moveCenter(m_initialGeometry.center());
    setGeometry(newGeom);

    m_childOffset = m_initialGeometry.topLeft() - newGeom.topLeft();
}
