#pragma once

#include "ControlButtonState.h"
#include "StaticConfiguration.h"

#include <QFrame>
#include <QPushButton>
#include <QMouseEvent>
#include <QTimer>
#include <unordered_map>

/**
 * A common gauge widget for brake pressure etc.
 */
class GaugeWidget : public QFrame
{
    Q_OBJECT
public:
    explicit GaugeWidget(QWidget* parent = nullptr);

    /**
     * Extracts the various properties given via the qt designer.
     */
    void init(int gaugeTransitionMs);
    
    void setValue(int value);

    void setInstantTransition(bool instant);
    
private:
    void setPixmap(QString const& pxUrl);
    void setValueInternal(int value);

    void handleTimeout();

    std::unordered_map<int, QString> m_valueMap;
    float m_coefficient = 1.0f;
    QTimer* m_timer;

    int m_targetValue = -1;
    int m_currentValue = -1;
    int m_delta = 0;
    int m_max = 0;
    int m_min = 0;

    bool m_instant = false;

    static const char* const m_valueMapProperty;
};
