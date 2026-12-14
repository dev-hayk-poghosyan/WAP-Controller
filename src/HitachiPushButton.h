#pragma once

#include "ControlButtonState.h"

#include <QMouseEvent>
#include <QFrame>
#include <QPushButton>

/**
 * Enhacement of standart QPushButton, that behaves like HitachiButton but switchable not pushable.
 */
class HitachiPushButton : public QPushButton
{
    Q_OBJECT
public:
    HitachiPushButton(QWidget *parent = nullptr);

    ControlButtonState state() const;

    void setControlButtonGeometry(const QRect &rect);
    void setState(ControlButtonState state);
    void setLampState(bool on);
    void initFromProperties();
signals:
    void stateChanged(ControlButtonState state);

private:
    virtual void mousePressEvent(QMouseEvent *event) override;
    virtual void mouseReleaseEvent(QMouseEvent *event) override;
    void ensureHitArea();

    ControlButtonState m_state = ControlButtonState::Indeterminate;
    QPushButton *m_controlButton = nullptr;
    QRect m_initialGeometry;
    bool m_initialGeometryCaptured = false;
    QPoint m_childOffset = QPoint(0, 0);
    QRect m_lastControlRect;
};
