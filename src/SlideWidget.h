#pragma once

#include <QFrame>
#include <QPixmap>
#include <QString>
#include <QTimer>
#include <QVector>

class SlideWidget : public QFrame
{
    Q_OBJECT
public:
    explicit SlideWidget(QWidget* parent = nullptr);

    void initFromProperties();
    void setTransitionMs(int milliseconds);
    void setInteractive(bool enabled);
    void setNotches(const QVector<float>& notches);

    void setPixmap(const QString& url);
    void setRange(float minValue, float maxValue);
    void setOffsetRange(float offsetAtMinPx, float offsetAtMaxPx);
    void setPivotNormalized(float x, float y);

    void setValue(float value);
    float value() const { return m_currentValue; }
    void ensureSlideBounds();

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
    float valueToOffset(float value) const;
    float offsetToValue(float offsetPx) const;
    float snapToNearestNotch(float value) const;
    float stepSize() const;

    QPixmap m_pixmap;
    QTimer m_timer;

    float m_min{0.f};
    float m_max{1.f};
    float m_offsetAtMin{0.f};
    float m_offsetAtMax{0.f};
    float m_pivotX{0.5f};
    float m_pivotY{0.5f};
    float m_currentValue{0.f};
    float m_targetValue{0.f};
    int m_transitionMs{16};
    bool m_interactive{false};
    bool m_dragging{false};
    float m_dragStartValue{0.f};
    float m_dragStartMouseY{0.f};
    QPointF m_drawOffset{0.f, 0.f};
    QVector<float> m_notches;
};
