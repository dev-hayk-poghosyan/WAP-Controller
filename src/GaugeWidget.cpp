#include "GaugeWidget.h"
#include <QVariant>
#include <QDebug>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>

const char* const GaugeWidget::m_valueMapProperty = "ValueMap";

GaugeWidget::GaugeWidget(QWidget* parent)
    : QFrame(parent)
    , m_timer(new QTimer(this))
{
}

void
GaugeWidget::init(int gaugeTransitionMs)
{
    const QString valueMap = property("PixmapTemplate").toString();
    m_min = property("Min").toInt();
    m_max = property("Max").toInt();
    const int pixmapCount = property("PixmapCount").toInt();

    for (int idx = 0; idx < pixmapCount; ++idx)
    {
        m_valueMap[idx] = valueMap.arg(idx, 3, 10, QChar('0'));
    }

    m_coefficient = (1.0f * (m_max - m_min)) / m_valueMap.size();

    m_timer->setInterval(gaugeTransitionMs);
    connect(m_timer, &QTimer::timeout, this, &GaugeWidget::handleTimeout);

    setValue(m_valueMap.begin()->first);
}

void GaugeWidget::setValue(int value)
{
    if (m_instant)
    {
        setValueInternal(std::clamp(value, m_min, m_max));
        m_timer->stop();
    }
    else
    {
        if (m_targetValue == value)
        {
            return;
        }

        m_delta = value > m_currentValue ? 1 : -1;
        m_targetValue = value;


        m_timer->start();
    }
}

void GaugeWidget::setInstantTransition(bool instant)
{
    m_instant = instant;
}

void GaugeWidget::setValueInternal(int value)
{
    if (m_currentValue == value)
    {
        return;
    }

    auto it = m_valueMap.find(static_cast<int>(value / m_coefficient));
    if (it == m_valueMap.cend())
    {
        if (!m_valueMap.empty())
        {
            qWarning() << "Suspicious value requested to set in " << objectName()
                << value << ". coef=" << m_coefficient;

            m_currentValue = m_valueMap.begin()->first;
            setPixmap(m_valueMap.begin()->second);
        }
        return;
    }

    m_currentValue = value;
    setPixmap(it->second);
}

void
GaugeWidget::setPixmap(QString const& pxUrl)
{
    static const auto templateStr =
        QStringLiteral(".GaugeWidget{border-image: url(\"%1\") 0 0 0 0 no-repeat no-repeat;}");

    setStyleSheet(templateStr.arg(pxUrl));
}

void GaugeWidget::handleTimeout()
{
    setValueInternal(std::clamp(m_currentValue + m_delta, m_min, m_max));

    if (m_currentValue == m_targetValue || m_currentValue == m_min || m_currentValue == m_max)
    {
        m_timer->stop();
        return;
    }

}
