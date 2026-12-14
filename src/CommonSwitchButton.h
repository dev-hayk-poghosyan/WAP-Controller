#pragma once

#include "ControlButtonState.h"

#include <QFrame>
#include <QPushButton>

/**
 * Basic implementation of switcher on the 80x panel.
 */
class CommonSwitchButton : public QFrame
{
    Q_OBJECT
public:
    explicit CommonSwitchButton(QWidget* parent = nullptr);

    /**
     * Extracts the various properties given via the qt designer.
     */
    void init();

    void increment();
    void decrement();

    void setValue(int value);
    void setValueNoSound(int value);
    int value() const { return m_value; }

    void setWrapping(bool wrapping);

signals:
    void valueChanged(int value);

protected:
    virtual void handleLessClicked() {}
    virtual void handleLessPressed();
    virtual void handleLessReleased() {}

    virtual void handleMoreClicked() {}
    virtual void handleMorePressed();
    virtual void handleMoreReleased() {}

private:
    void setPixmap(QString const& pxUrl);
    void setValueInternal(int value, bool playSound = true);
     
    int m_value = 0;
    QStringList m_valueList;
    bool m_wrapping = false;
};
