#include "CommonSwitchButton.h"
#include "TouchablePushButton.h"
#include <QSound>
#include <QVariant>
#include <QDebug>

CommonSwitchButton::CommonSwitchButton(QWidget* parent)
    : QFrame(parent)
{
    setAttribute(Qt::WA_AcceptTouchEvents, true);
    setAttribute(Qt::WA_TouchPadAcceptSingleTouchEvents, true);
}

void
CommonSwitchButton::init()
{
    m_valueList = property("ValueList").toStringList();
    auto lessButton = new TouchablePushButton(this);
    lessButton->setGeometry(property("LessButtonGeometry").toRect());

    auto moreButton = new TouchablePushButton(this);
    moreButton->setGeometry(property("MoreButtonGeometry").toRect());

    connect(lessButton, &TouchablePushButton::clicked, this, &CommonSwitchButton::handleLessClicked);
    connect(lessButton, &TouchablePushButton::pressed, this, &CommonSwitchButton::handleLessPressed);
    connect(lessButton, &TouchablePushButton::released, this, &CommonSwitchButton::handleLessReleased);

    connect(moreButton, &TouchablePushButton::clicked, this, &CommonSwitchButton::handleMoreClicked);
    connect(moreButton, &TouchablePushButton::pressed, this, &CommonSwitchButton::handleMorePressed);
    connect(moreButton, &TouchablePushButton::released, this, &CommonSwitchButton::handleMoreReleased);

}

void CommonSwitchButton::increment()
{
    handleMorePressed();
}

void CommonSwitchButton::decrement()
{
    handleLessPressed();
}

void
CommonSwitchButton::setValue(int value)
{
    value = std::clamp(value, 0, m_valueList.size() - 1);

    setPixmap(m_valueList[value]);
    setValueInternal(value);
}

void CommonSwitchButton::setValueNoSound(int value)
{
    value = std::clamp(value, 0, m_valueList.size() - 1);

    setPixmap(m_valueList[value]);
    setValueInternal(value, false);
}

void CommonSwitchButton::setWrapping(bool wrapping)
{
    m_wrapping = wrapping;
}

void CommonSwitchButton::handleLessPressed()
{
    if (m_wrapping && m_value == 0)
    {
        setValue(m_valueList.size() - 1);
        return;
    }

    setValue(m_value - 1);

}

void CommonSwitchButton::handleMorePressed()
{
    if (m_wrapping && m_value == m_valueList.size() - 1)
    {
        setValue(0);
        return;
    }

    setValue(m_value + 1);
}

void
CommonSwitchButton::setPixmap(QString const& pxUrl)
{
    static const auto templateStr =
        QStringLiteral("QFrame{border-image: url(\"%1\") 0 0 0 0 no-repeat no-repeat;}");

    setStyleSheet(templateStr.arg(pxUrl));
}

void
CommonSwitchButton::setValueInternal(int value, bool playSound)
{
    if (m_value == value)
        return;

    m_value = value;
    if (playSound)
    {
        const QVariant soundPlayData = property("Sound");
        const QString sound = soundPlayData.isNull()
            ? QStringLiteral(":/sounds/ButtonBig_Press.wav")
            : soundPlayData.toString();

        QSound::play(sound);
    }

    emit valueChanged(m_value);
}
