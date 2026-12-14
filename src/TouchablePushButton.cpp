#include "TouchablePushButton.h"
#include <QDebug>

TouchablePushButton::TouchablePushButton(QWidget* parent)
    : QPushButton(parent)
{
    setAttribute(Qt::WA_AcceptTouchEvents, true);
    setAttribute(Qt::WA_TouchPadAcceptSingleTouchEvents, true);
}

bool TouchablePushButton::event(QEvent* event)
{
    if (event->type() == QEvent::TouchBegin)
    {
        emit pressed();

        event->accept();
        return true;
    }
    else if (event->type() == QEvent::TouchEnd)
    {
        emit released();

        event->accept();
        return true;
    }
    else if (event->type() == QEvent::TouchUpdate)
    {
        event->accept();
        return true;
    }

    return QPushButton::event(event);
}

void TouchablePushButton::mousePressEvent(QMouseEvent* event)
{
    if (event->source() == Qt::MouseEventSynthesizedBySystem) {
        event->accept();
        return;
    }

    QPushButton::mousePressEvent(event);
}

void TouchablePushButton::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->source() == Qt::MouseEventSynthesizedBySystem) {
        event->accept();
        return;
    }

    QPushButton::mouseReleaseEvent(event);
}
