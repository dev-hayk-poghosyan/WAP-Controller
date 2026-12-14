#include "RadioHandsetWidget.h"
#include <QVariant>

const char* const RadioHandsetWidget::m_animationListProperty = "AnimationList";
const char* const RadioHandsetWidget::m_tangentPressedProperty = "TangentPressed";
const char* const RadioHandsetWidget::m_tangentGeometry = "TangentGeometry";
const char* const RadioHandsetWidget::m_handsetGeometry = "HandsetGeometry";

RadioHandsetWidget::RadioHandsetWidget(QWidget* parent)
    : QFrame(parent)
    , m_pttButton(new TouchablePushButton(this))
    , m_handsetButton(new QPushButton(this))
{
    m_timer.setInterval(50);

    m_pttButton->setVisible(false);
    m_pttButton->setCursor(Qt::PointingHandCursor);
    m_pttButton->setStyleSheet("background:transparent; border:none");

    m_handsetButton->stackUnder(m_pttButton);
    m_handsetButton->setCursor(Qt::PointingHandCursor);
    m_handsetButton->setStyleSheet("background:transparent; border:none");

    connect(m_pttButton, &TouchablePushButton::pressed,  this, &RadioHandsetWidget::handlePttPressed);
    connect(m_pttButton, &TouchablePushButton::released, this, &RadioHandsetWidget::handlePttReleased);
    connect(m_handsetButton, &QPushButton::pressed, this, &RadioHandsetWidget::handleHandsetToggleRequest);
    connect(&m_timer, &QTimer::timeout, this, &RadioHandsetWidget::handleTimeout);
}

void
RadioHandsetWidget::init()
{
    m_animationList = property(m_animationListProperty).toStringList();
    m_tangentPressedPix = property(m_tangentPressedProperty).toString();
    m_pttButton->setGeometry(property(m_tangentGeometry).toRect());
    m_handsetButton->setGeometry(property(m_handsetGeometry).toRect());
}

void
RadioHandsetWidget::setHandsetState(RadioHandsetState state)
{
    if (m_state == state)
        return;

    if (state == RadioHandsetState::Down)
    {
        startHangUpAnimation();
    }
    else if (state == RadioHandsetState::Up)
    {
        startPickUpAnimation();
    }
}

void
RadioHandsetWidget::handlePttPressed()
{
    setPixmap(m_tangentPressedPix);
    setStateAndEmit(RadioHandsetState::PttPressed);
}

void
RadioHandsetWidget::handlePttReleased()
{
    setPixmap(m_animationList.back());
    setStateAndEmit(RadioHandsetState::PttReleased);
}

void
RadioHandsetWidget::handleHandsetToggleRequest()
{
    if (m_state != RadioHandsetState::Down)
    {
        startHangUpAnimation();
    }
    else
    {
        startPickUpAnimation();
    }
}

void
RadioHandsetWidget::handleTimeout()
{
    setPixmap(m_animationList[m_animationIdx]);

    m_animationIdx += m_animationDirection;
    if (m_animationIdx == -1)
    {
        m_timer.stop();
        setStateAndEmit(RadioHandsetState::Down);
    }

    if (m_animationIdx == m_animationList.size())
    {
        m_timer.stop();
        m_pttButton->setVisible(true);

        setStateAndEmit(RadioHandsetState::Up);
    }
}

void
RadioHandsetWidget::startPickUpAnimation()
{
    m_animationDirection = 1;
    m_animationIdx = 0;
    m_timer.start();
}

void
RadioHandsetWidget::startHangUpAnimation()
{
    m_animationDirection = -1;
    m_animationIdx = m_animationList.size() - 1;
    m_timer.start();

    m_pttButton->setVisible(false);
}

void
RadioHandsetWidget::setPixmap(QString const& pxUrl)
{
    static const auto templateStr =
        QStringLiteral("QFrame{border-image: url(\"%1\") 0 0 0 0 repeat repeat;}");

    setStyleSheet(templateStr.arg(pxUrl));
}

void
RadioHandsetWidget::setStateAndEmit(RadioHandsetState state)
{
    m_state = state;
    emit stateChanged(m_state);
}
