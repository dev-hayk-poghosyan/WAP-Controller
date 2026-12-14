#pragma once

#include <QFrame>
#include <QPixmap>
#include <QString>
#include <QTimer>
#include <QVector>

class RotateWidget : public QFrame
{
    Q_OBJECT
public:
    explicit RotateWidget(QWidget* parent = nullptr);

    void initFromProperties();
    void setTransitionMs(int milliseconds);
    void setInteractive(bool enabled);
    void setNotches(const QVector<float>& notches);
    void setNotches(const QVector<float>& notches, const QVector<float>& anglesDeg);
    void setContinuousNotchRange(float fromNotch, float toNotch);

    void setPixmap(const QString& url);
    void setRange(float minValue, float maxValue);
    void setAngleRange(float angleAtMinDeg, float angleAtMaxDeg);
    void setPivotNormalized(float x, float y);
    void setPivotPixels(float x, float y);

    void setValue(float value);
    float value() const { return m_currentValue; }
    void ensureRotationBounds();

signals:
    void valueChanged(float value);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    void handleTimeout();
    void setValueImmediate(float value, bool notify);
    float valueToAngle(float value) const;
    float angleToValue(float angleDeg) const;
    float snapToNearestNotch(float value) const;
    float snapToNearestNotchByAngle(float angleDeg) const;
    bool hasNotchAngles() const;
    bool inContinuousNotchRange(float value) const;
    float stepSize() const;
    QPointF pivotInPixmap() const;
    float mouseAngleDeg(const QPointF& pos) const;
    float shortestAngleDeltaDeg(float fromDeg, float toDeg) const;

    QPixmap m_pixmap;
    QTimer m_timer;

    float m_min{0.f};
    float m_max{1.f};
    float m_angleAtMin{0.f};
    float m_angleAtMax{270.f};
    float m_pivotX{0.5f};
    float m_pivotY{0.5f};
    bool m_pivotNormalized{true};
    float m_currentValue{0.f};
    float m_targetValue{0.f};
    int m_transitionMs{16};
    bool m_interactive{false};
    bool m_dragging{false};
    float m_dragStartValue{0.f};
    float m_dragAngleDeg{0.f};
    float m_lastMouseAngleDeg{0.f};
    QPointF m_drawOffset{0.f, 0.f};
    QVector<float> m_notches;
    QVector<float> m_notchAngles;
    bool m_hasContinuousNotchRange{false};
    float m_continuousNotchFrom{0.f};
    float m_continuousNotchTo{0.f};
};
