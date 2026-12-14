#pragma once

#include <QEvent>
#include <QMouseEvent>
#include <QPushButton>

/**
 * Enhacement of standart QPushButton, that correctly works in touchscreens.
 */
class TouchablePushButton : public QPushButton
{
    Q_OBJECT
public:
    TouchablePushButton(QWidget* parent = nullptr);

protected:
    virtual bool event(QEvent* event) override;
    virtual void mousePressEvent(QMouseEvent* event) override;
    virtual void mouseReleaseEvent(QMouseEvent* event) override;
};
