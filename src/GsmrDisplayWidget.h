#pragma once

#include <QFrame>
#include <array>

class GsmrDisplayWidget : public QFrame
{
public:
    GsmrDisplayWidget(QWidget* parent = nullptr);

    void setText(QString const& str);

    virtual void paintEvent(QPaintEvent* event) override;

private:
    QSize const m_cellSize{ 15, 22 };
    QSize const m_symbolSize{ 11, 17 };
    std::unordered_map<char, QPixmap> const m_pixmapRepo;
    QString m_text;
};
