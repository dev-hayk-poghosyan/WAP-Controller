#pragma once

#include "RadioHandsetState.h"
#include "TouchablePushButton.h"
#include <QFrame>
#include <QPushButton>
#include <QTimer>
#include <array>

class RadioHandsetWidget : public QFrame
{
    Q_OBJECT
public:
    explicit RadioHandsetWidget(QWidget* parent = nullptr);

    /**
     * Extracts the various properties given via the qt designer.
     */
    void init();

    void setHandsetState(RadioHandsetState state);

signals:
    void stateChanged(RadioHandsetState state);

private: 
    void handlePttPressed();
    void handlePttReleased();
    void handleHandsetToggleRequest();
    void handleTimeout();

    void startPickUpAnimation();
    void startHangUpAnimation();
    void setPixmap(QString const& pxUrl);
    void setStateAndEmit(RadioHandsetState state);

    RadioHandsetState m_state = RadioHandsetState::Down;
    int m_animationIdx = 0;
    int m_animationDirection = 0;

    QTimer m_timer;
    QStringList m_animationList;
    QString m_tangentPressedPix;

    /*
     * Transparent button covers the red(ptt) button on the handset.
     * User pressed that area which fires the event and we set the pixmaps with pressed ptt.
     */
    TouchablePushButton* m_pttButton = nullptr;

    /*
     * Transparent button covers the handset.
     * User pressed that area which fires the event and we start
     * an animation of the picking or the hanging.
     */
    QPushButton* m_handsetButton = nullptr;

    static const char* const m_animationListProperty;
    static const char* const m_tangentPressedProperty;
    static const char* const m_tangentGeometry;
    static const char* const m_handsetGeometry;
};
