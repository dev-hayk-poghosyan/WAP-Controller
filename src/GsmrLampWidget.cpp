#include "GsmrLampWidget.h"

GsmrLampWidget::GsmrLampWidget(QWidget* parent)
    : QPushButton(parent)
{
    setAttribute(Qt::WA_AcceptTouchEvents, true);
    setAttribute(Qt::WA_TouchPadAcceptSingleTouchEvents, true);
}

bool GsmrLampWidget::event(QEvent* event)
{
    if (event->type() == QEvent::TouchBegin)
    {
        m_icon = icon();
        setIcon(m_icon.pixmap(size(), QIcon::Normal, QIcon::On));
        emit pressed();

        event->accept();
        return true;
    }
    else if (event->type() == QEvent::TouchEnd)
    {
        setIcon(m_icon);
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

void
GsmrLampWidget::mousePressEvent(QMouseEvent* event)
{
    if (event->source() == Qt::MouseEventSynthesizedBySystem)
    {
        event->accept();
        return;
    }

    m_icon = icon();
    setIcon(m_icon.pixmap(size(), QIcon::Normal, QIcon::On));

    QPushButton::mousePressEvent(event);
}

void
GsmrLampWidget::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->source() == Qt::MouseEventSynthesizedBySystem)
    {
        event->accept();
        return;
    }

    setIcon(m_icon);
    QPushButton::mouseReleaseEvent(event);
}
