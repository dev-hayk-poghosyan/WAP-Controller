#include "SlideWidget.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPaintEvent>
#include <QVariant>
#include <QtMath>

#include <algorithm>

SlideWidget::SlideWidget(QWidget* parent)
    : QFrame(parent)
{
    setAttribute(Qt::WA_TranslucentBackground, true);
    setFrameShape(QFrame::NoFrame);

    m_timer.setInterval(m_transitionMs);
    connect(&m_timer, &QTimer::timeout, this, &SlideWidget::handleTimeout);
}

void SlideWidget::initFromProperties()
{
    const auto readFloat = [this](const char* name, float& out)
    {
        const QVariant variant = property(name);
        if (!variant.isNull())
        {
            out = variant.toFloat();
        }
    };

    const QVariant pixmap = property("Pixmap");
    if (!pixmap.isNull())
    {
        setPixmap(pixmap.toString());
    }

    readFloat("Min", m_min);
    readFloat("Max", m_max);
    readFloat("OffsetAtMin", m_offsetAtMin);
    readFloat("OffsetAtMax", m_offsetAtMax);
    readFloat("PivotX", m_pivotX);
    readFloat("PivotY", m_pivotY);

    const QVariant transitionMs = property("TransitionMs");
    if (!transitionMs.isNull())
    {
        setTransitionMs(transitionMs.toInt());
    }

    update();
}

void SlideWidget::setTransitionMs(int milliseconds)
{
    m_transitionMs = milliseconds;
    if (milliseconds > 0)
    {
        m_timer.setInterval(milliseconds);
    }
}

void SlideWidget::setInteractive(bool enabled)
{
    m_interactive = enabled;
}

void SlideWidget::setNotches(const QVector<float>& notches)
{
    m_notches = notches;
}

void SlideWidget::setPixmap(const QString& url)
{
    m_pixmap = QPixmap(url);
    update();
}

void SlideWidget::setRange(float minValue, float maxValue)
{
    m_min = minValue;
    m_max = maxValue;
    update();
}

void SlideWidget::setOffsetRange(float offsetAtMinPx, float offsetAtMaxPx)
{
    m_offsetAtMin = offsetAtMinPx;
    m_offsetAtMax = offsetAtMaxPx;
    update();
}

void SlideWidget::setPivotNormalized(float x, float y)
{
    m_pivotX = x;
    m_pivotY = y;
    update();
}

void SlideWidget::setValue(float value)
{
    if (m_dragging)
    {
        return;
    }

    if (m_transitionMs <= 0)
    {
        setValueImmediate(value, false);
        return;
    }

    if (qFuzzyCompare(m_targetValue, value))
    {
        return;
    }

    m_targetValue = value;
    if (!m_timer.isActive())
    {
        m_timer.start();
    }
}

void SlideWidget::setValueImmediate(float value, bool notify)
{
    const float clamped = std::clamp(value, std::min(m_min, m_max), std::max(m_min, m_max));
    m_timer.stop();
    if (qFuzzyCompare(m_currentValue, clamped) && qFuzzyCompare(m_targetValue, clamped))
    {
        return;
    }

    m_currentValue = clamped;
    m_targetValue = clamped;
    update();
    if (notify)
    {
        emit valueChanged(m_currentValue);
    }
}

float SlideWidget::stepSize() const
{
    const float range = qAbs(m_max - m_min);
    return range > 1e-6f ? range / 250.f : 0.05f;
}

void SlideWidget::handleTimeout()
{
    const float step = stepSize();
    const float diff = m_targetValue - m_currentValue;

    if (qAbs(diff) <= step)
    {
        m_currentValue = m_targetValue;
        m_timer.stop();
    }
    else
    {
        m_currentValue += (diff > 0.f) ? step : -step;
    }

    update();
}

float SlideWidget::valueToOffset(float value) const
{
    if (qFuzzyCompare(m_min, m_max))
    {
        return m_offsetAtMin;
    }

    const float fraction = (value - m_min) / (m_max - m_min);
    const float clamped = std::clamp(fraction, 0.f, 1.f);
    const float offset = m_offsetAtMin + clamped * (m_offsetAtMax - m_offsetAtMin);
    return offset;
}

float SlideWidget::offsetToValue(float offsetPx) const
{
    if (qFuzzyCompare(m_offsetAtMin, m_offsetAtMax))
    {
        return m_min;
    }

    const float fraction = (offsetPx - m_offsetAtMin) / (m_offsetAtMax - m_offsetAtMin);
    const float clamped = std::clamp(fraction, 0.f, 1.f);
    const float mappedValue = m_min + clamped * (m_max - m_min);
    return mappedValue;
}

void SlideWidget::ensureSlideBounds()
{
    if (m_pixmap.isNull())
    {
        return;
    }

    const float pixmapW = static_cast<float>(m_pixmap.width());
    const float pixmapH = static_cast<float>(m_pixmap.height());

    auto rectAtOffset = [&](float offsetPx) {
        return QRectF(-pixmapW * 0.5f, -pixmapH * 0.5f + offsetPx, pixmapW, pixmapH);
    };

    QRectF bounds = rectAtOffset(m_offsetAtMin);
    bounds |= rectAtOffset(m_offsetAtMax);
    bounds |= rectAtOffset(0.5f * (m_offsetAtMin + m_offsetAtMax));

    const float pad = 2.f;
    bounds.adjust(-pad, -pad, pad, pad);

    const QPoint pivotInParent = mapToParent(QPoint(
        qRound(width() * m_pivotX),
        qRound(height() * m_pivotY)));
    m_drawOffset = {-bounds.left(), -bounds.top()};
    setGeometry(
        qRound(pivotInParent.x() - m_drawOffset.x()),
        qRound(pivotInParent.y() - m_drawOffset.y()),
        qMax(1, qRound(bounds.width())),
        qMax(1, qRound(bounds.height())));
    update();
}

float SlideWidget::snapToNearestNotch(float value) const
{
    if (m_notches.isEmpty())
    {
        return value;
    }

    float best = m_notches.front();
    float bestDist = qAbs(value - best);
    for (float notch : m_notches)
    {
        const float dist = qAbs(value - notch);
        if (dist < bestDist)
        {
            bestDist = dist;
            best = notch;
        }
    }
    return best;
}

void SlideWidget::mousePressEvent(QMouseEvent* event)
{
    if (!m_interactive || event->button() != Qt::LeftButton)
    {
        QFrame::mousePressEvent(event);
        return;
    }

    m_dragging = true;
    m_timer.stop();
    m_dragStartValue = m_currentValue;
    m_dragStartMouseY = static_cast<float>(event->localPos().y());
    grabMouse();
    event->accept();
}

void SlideWidget::mouseMoveEvent(QMouseEvent* event)
{
    if (!m_dragging)
    {
        QFrame::mouseMoveEvent(event);
        return;
    }

    const float deltaY = static_cast<float>(event->localPos().y()) - m_dragStartMouseY;
    const float offset = valueToOffset(m_dragStartValue) + deltaY;
    const bool notify = m_notches.isEmpty();
    setValueImmediate(offsetToValue(offset), notify);
    event->accept();
}

void SlideWidget::mouseReleaseEvent(QMouseEvent* event)
{
    if (!m_dragging || event->button() != Qt::LeftButton)
    {
        QFrame::mouseReleaseEvent(event);
        return;
    }

    m_dragging = false;
    releaseMouse();
    if (!m_notches.isEmpty())
    {
        const float snapped = snapToNearestNotch(m_currentValue);
        setValueImmediate(snapped, false);
        if (!qFuzzyCompare(snapped, m_dragStartValue))
        {
            emit valueChanged(snapped);
        }
    }
    event->accept();
}

void SlideWidget::paintEvent(QPaintEvent* event)
{
    QFrame::paintEvent(event);

    if (m_pixmap.isNull())
    {
        return;
    }

    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);

    const float originX = m_drawOffset.isNull()
        ? width() * m_pivotX
        : static_cast<float>(m_drawOffset.x());
    const float originY = m_drawOffset.isNull()
        ? height() * m_pivotY
        : static_cast<float>(m_drawOffset.y());

    const float x = originX - m_pixmap.width() * 0.5f;
    const float y = originY - m_pixmap.height() * 0.5f
        + valueToOffset(m_currentValue);
    painter.drawPixmap(QPointF(x, y), m_pixmap);
}
