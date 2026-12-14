#pragma once

#include <QPushButton>
#include <QMouseEvent>

class GsmrLampWidget : public QPushButton
{
public:
    explicit GsmrLampWidget(QWidget* parent = nullptr);

protected:
    virtual void mousePressEvent(QMouseEvent* event) override;
    virtual void mouseReleaseEvent(QMouseEvent* event) override;
    virtual bool event(QEvent* event) override;

private:
    QIcon m_icon;

};
