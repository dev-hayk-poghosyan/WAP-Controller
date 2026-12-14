#pragma once

#include "ControlButtonState.h"

#include <QMouseEvent>
#include <QFrame>
#include <QPushButton>

/**
 * A pushable button with a cup to avoid accidentally pressing.
 */
class CupButton : public QFrame
{
    Q_OBJECT
public:
    explicit CupButton(QWidget* parent = nullptr);
    void init();

    void setLampState(bool on);
    void setPressed(bool pressed);
    void setSilent(bool silent);

    ControlButtonState state() const;

signals:
    void stateChanged(ControlButtonState state);

private:
    void setStateInternal(ControlButtonState state);
    void setPixmap(QString const& pxUrl);

    ControlButtonState m_state = ControlButtonState::Indeterminate;
    QPushButton* m_cupOpener = nullptr;
    bool m_silent = false;

    static const char* const m_cupGeometryProperty;
    static const char* const m_cupGeometryProperty2;
    static const char* const m_controlGeometryProperty;
    static const char* const m_cupClosedOffProperty;
    static const char* const m_cupClosedOnProperty;

};
