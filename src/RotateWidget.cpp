#include "RotateWidget.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPaintEvent>
#include <QTransform>
#include <QVariant>
#include <QtMath>

#include <algorithm>
#include <cmath>

RotateWidget::RotateWidget(QWidget* parent)
    : QFrame(parent)
{
    setAttribute(Qt::WA_TranslucentBackground, true);
    setFrameShape(QFrame::NoFrame);

    m_timer.setInterval(m_transitionMs);
    connect(&m_timer, &QTimer::timeout, this, &RotateWidget::handleTimeout);
}

void RotateWidget::initFromProperties()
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
    readFloat("AngleAtMin", m_angleAtMin);
    readFloat("AngleAtMax", m_angleAtMax);
    readFloat("PivotX", m_pivotX);
    readFloat("PivotY", m_pivotY);

    const QVariant pivotNormalized = property("PivotNormalized");
    if (!pivotNormalized.isNull())
    {
        m_pivotNormalized = pivotNormalized.toBool();
    }

    const QVariant transitionMs = property("TransitionMs");
    if (!transitionMs.isNull())
    {
        setTransitionMs(transitionMs.toInt());
    }

    update();
}

void RotateWidget::setTransitionMs(int milliseconds)
{
    m_transitionMs = milliseconds;
    if (milliseconds > 0)
    {
        m_timer.setInterval(milliseconds);
    }
}

void RotateWidget::setInteractive(bool enabled)
{
    m_interactive = enabled;
}

void RotateWidget::setNotches(const QVector<float>& notches)
{
    m_notches = notches;
    m_notchAngles.clear();
}

void RotateWidget::setNotches(const QVector<float>& notches, const QVector<float>& anglesDeg)
{
    if (notches.size() != anglesDeg.size() || notches.isEmpty())
    {
        m_notches = notches;
        m_notchAngles.clear();
        return;
    }

    m_notches = notches;
    m_notchAngles = anglesDeg;
    m_angleAtMin = m_notchAngles.front();
    m_angleAtMax = m_notchAngles.back();
}

void RotateWidget::setContinuousNotchRange(float fromNotch, float toNotch)
{
    m_hasContinuousNotchRange = true;
    m_continuousNotchFrom = std::min(fromNotch, toNotch);
    m_continuousNotchTo = std::max(fromNotch, toNotch);
}

void RotateWidget::setPixmap(const QString& url)
{
    m_pixmap = QPixmap(url);
    update();
}

void RotateWidget::setRange(float minValue, float maxValue)
{
    m_min = minValue;
    m_max = maxValue;
    update();
}

void RotateWidget::setAngleRange(float angleAtMinDeg, float angleAtMaxDeg)
{
    m_angleAtMin = angleAtMinDeg;
    m_angleAtMax = angleAtMaxDeg;
    update();
}

void RotateWidget::setPivotNormalized(float x, float y)
{
    m_pivotNormalized = true;
    m_pivotX = x;
    m_pivotY = y;
    update();
}

void RotateWidget::setPivotPixels(float x, float y)
{
    m_pivotNormalized = false;
    m_pivotX = x;
    m_pivotY = y;
    update();
}

void RotateWidget::setValue(float value)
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

void RotateWidget::setValueImmediate(float value, bool notify)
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

float RotateWidget::stepSize() const
{
    const float range = qAbs(m_max - m_min);
    return range > 1e-6f ? range / 250.f : 0.05f;
}

void RotateWidget::handleTimeout()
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

float RotateWidget::valueToAngle(float value) const
{
    if (hasNotchAngles())
    {
        if (m_notches.size() == 1)
        {
            return m_notchAngles.front();
        }

        for (int i = 0; i < m_notches.size() - 1; ++i)
        {
            const float valueStart = m_notches[i];
            const float valueEnd = m_notches[i + 1];
            const float segmentMin = std::min(valueStart, valueEnd);
            const float segmentMax = std::max(valueStart, valueEnd);
            if (value >= segmentMin && value <= segmentMax)
            {
                if (qFuzzyCompare(valueStart, valueEnd))
                {
                    return m_notchAngles[i];
                }
                const float fraction = (value - valueStart) / (valueEnd - valueStart);
                const float mappedAngle = m_notchAngles[i]
                    + fraction * (m_notchAngles[i + 1] - m_notchAngles[i]);
                return mappedAngle;
            }
        }

        const float mappedAngle = (value < m_notches.front())
            ? m_notchAngles.front()
            : m_notchAngles.back();
        return mappedAngle;
    }

    if (qFuzzyCompare(m_min, m_max))
    {
        return m_angleAtMin;
    }

    const float fraction = (value - m_min) / (m_max - m_min);
    const float clamped = std::clamp(fraction, 0.f, 1.f);
    const float mappedAngle = m_angleAtMin + clamped * (m_angleAtMax - m_angleAtMin);
    return mappedAngle;
}

float RotateWidget::angleToValue(float angleDeg) const
{
    if (hasNotchAngles())
    {
        if (m_notchAngles.size() == 1)
        {
            return m_notches.front();
        }

        for (int i = 0; i < m_notchAngles.size() - 1; ++i)
        {
            const float angleStart = m_notchAngles[i];
            const float angleEnd = m_notchAngles[i + 1];
            const float segmentMin = std::min(angleStart, angleEnd);
            const float segmentMax = std::max(angleStart, angleEnd);
            if (angleDeg >= segmentMin && angleDeg <= segmentMax)
            {
                if (qFuzzyCompare(angleStart, angleEnd))
                {
                    return m_notches[i];
                }
                const float fraction = (angleDeg - angleStart) / (angleEnd - angleStart);
                const float mappedValue = m_notches[i]
                    + fraction * (m_notches[i + 1] - m_notches[i]);
                return mappedValue;
            }
        }

        const float mappedValue =
            (qAbs(angleDeg - m_notchAngles.front()) <= qAbs(angleDeg - m_notchAngles.back()))
                ? m_notches.front()
                : m_notches.back();
        return mappedValue;
    }

    if (qFuzzyCompare(m_angleAtMin, m_angleAtMax))
    {
        return m_min;
    }

    const float fraction = (angleDeg - m_angleAtMin) / (m_angleAtMax - m_angleAtMin);
    const float clamped = std::clamp(fraction, 0.f, 1.f);
    const float mappedValue = m_min + clamped * (m_max - m_min);
    return mappedValue;
}

bool RotateWidget::hasNotchAngles() const
{
    return m_notchAngles.size() == m_notches.size() && !m_notchAngles.isEmpty();
}

bool RotateWidget::inContinuousNotchRange(float value) const
{
    if (!m_hasContinuousNotchRange)
    {
        return false;
    }

    const bool inRange = (value >= m_continuousNotchFrom) && (value <= m_continuousNotchTo);
    return inRange;
}

float RotateWidget::snapToNearestNotch(float value) const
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

float RotateWidget::snapToNearestNotchByAngle(float angleDeg) const
{
    int bestIndex = 0;
    float bestDist = qAbs(shortestAngleDeltaDeg(angleDeg, m_notchAngles.front()));
    for (int i = 1; i < m_notchAngles.size(); ++i)
    {
        const float dist = qAbs(shortestAngleDeltaDeg(angleDeg, m_notchAngles[i]));
        if (dist < bestDist)
        {
            bestDist = dist;
            bestIndex = i;
        }
    }
    return m_notches[bestIndex];
}

QPointF RotateWidget::pivotInPixmap() const
{
    if (m_pivotNormalized)
    {
        return {m_pixmap.width() * m_pivotX, m_pixmap.height() * m_pivotY};
    }

    return {m_pivotX, m_pivotY};
}

void RotateWidget::ensureRotationBounds()
{
    if (m_pixmap.isNull())
    {
        return;
    }

    const QPointF pivot = pivotInPixmap();
    const QRectF pixmapRect(0.f, 0.f, m_pixmap.width(), m_pixmap.height());

    auto mappedForAngle = [&](float angleDeg) {
        QTransform transform;
        transform.translate(pivot.x(), pivot.y());
        transform.rotate(angleDeg);
        transform.translate(-pivot.x(), -pivot.y());
        return transform.mapRect(pixmapRect);
    };

    QRectF bounds = mappedForAngle(m_angleAtMin);
    bounds |= mappedForAngle(m_angleAtMax);
    bounds |= mappedForAngle(0.5f * (m_angleAtMin + m_angleAtMax));
    for (float angleDeg : m_notchAngles)
    {
        bounds |= mappedForAngle(angleDeg);
    }

    const float pad = 2.f;
    bounds.adjust(-pad, -pad, pad, pad);

    m_drawOffset = {-bounds.left(), -bounds.top()};
    const QPoint topLeft = pos();
    setGeometry(
        topLeft.x() + qRound(bounds.left()),
        topLeft.y() + qRound(bounds.top()),
        qMax(1, qRound(bounds.width())),
        qMax(1, qRound(bounds.height())));
    update();
}

float RotateWidget::mouseAngleDeg(const QPointF& pos) const
{
    const QPointF delta = pos - (m_drawOffset + pivotInPixmap());
    return static_cast<float>(qRadiansToDegrees(std::atan2(delta.y(), delta.x())));
}

float RotateWidget::shortestAngleDeltaDeg(float fromDeg, float toDeg) const
{
    return std::remainder(toDeg - fromDeg, 360.f);
}

void RotateWidget::mousePressEvent(QMouseEvent* event)
{
    if (!m_interactive || event->button() != Qt::LeftButton)
    {
        QFrame::mousePressEvent(event);
        return;
    }

    m_dragging = true;
    m_timer.stop();
    m_dragStartValue = m_currentValue;
    m_dragAngleDeg = valueToAngle(m_currentValue);
    m_lastMouseAngleDeg = mouseAngleDeg(event->localPos());
    grabMouse();
    event->accept();
}

void RotateWidget::mouseMoveEvent(QMouseEvent* event)
{
    if (!m_dragging)
    {
        QFrame::mouseMoveEvent(event);
        return;
    }

    const float mouseAngle = mouseAngleDeg(event->localPos());
    m_dragAngleDeg += shortestAngleDeltaDeg(m_lastMouseAngleDeg, mouseAngle);
    m_lastMouseAngleDeg = mouseAngle;
    const float nextValue = angleToValue(m_dragAngleDeg);
    const bool notify = m_notches.isEmpty() || inContinuousNotchRange(nextValue);
    setValueImmediate(nextValue, notify);
    event->accept();
}

void RotateWidget::mouseReleaseEvent(QMouseEvent* event)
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
        float releaseValue = angleToValue(m_dragAngleDeg);
        if (!inContinuousNotchRange(releaseValue))
        {
            if (!m_notchAngles.isEmpty())
            {
                releaseValue = snapToNearestNotchByAngle(m_dragAngleDeg);
            }
            else
            {
                releaseValue = snapToNearestNotch(m_currentValue);
            }
        }
        setValueImmediate(releaseValue, false);
        if (!qFuzzyCompare(releaseValue, m_dragStartValue))
        {
            emit valueChanged(releaseValue);
        }
    }
    event->accept();
}

void RotateWidget::paintEvent(QPaintEvent* event)
{
    QFrame::paintEvent(event);

    if (m_pixmap.isNull())
    {
        return;
    }

    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
    painter.setRenderHint(QPainter::Antialiasing, true);

    const QPointF pivot = pivotInPixmap();
    painter.translate(m_drawOffset + pivot);
    painter.rotate(valueToAngle(m_currentValue));
    painter.drawPixmap(-pivot, m_pixmap);
}
