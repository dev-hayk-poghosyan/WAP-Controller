#include "GsmrDisplayWidget.h"

#include <QPainter>
#include <QLabel>
#include <unordered_map>

namespace
{
std::vector<std::pair<char, QString>> symbolPixmapRepo =
{
    {'*', ":/gsmr_icons/GSMRText/20-0A.png" },
    {'+', ":/gsmr_icons/GSMRText/20-0B.png" },
    {',', ":/gsmr_icons/GSMRText/20-0C.png" },
    {'-', ":/gsmr_icons/GSMRText/20-0D.png" },
    {'.', ":/gsmr_icons/GSMRText/20-0E.png" },
    {'/', ":/gsmr_icons/GSMRText/20-0F.png" },
    {'!', ":/gsmr_icons/GSMRText/20-01.png" },
    {'"', ":/gsmr_icons/GSMRText/20-02.png" },
    {'#', ":/gsmr_icons/GSMRText/20-03.png" },
    {'$', ":/gsmr_icons/GSMRText/20-05.png" },
    {'&', ":/gsmr_icons/GSMRText/20-06.png" },
    {'\'', ":/gsmr_icons/GSMRText/20-07.png" },
    {'(', ":/gsmr_icons/GSMRText/20-08.png" },
    {')', ":/gsmr_icons/GSMRText/20-09.png" },

    {'0', ":/gsmr_icons/GSMRText/30-00.png" },
    {':', ":/gsmr_icons/GSMRText/30-0A.png" },
    {';', ":/gsmr_icons/GSMRText/30-0B.png" },
    {'<', ":/gsmr_icons/GSMRText/30-0C.png" },
    {'=', ":/gsmr_icons/GSMRText/30-0D.png" },
    {'>', ":/gsmr_icons/GSMRText/30-0E.png" },
    {'?', ":/gsmr_icons/GSMRText/30-0F.png" },
    {'1', ":/gsmr_icons/GSMRText/30-01.png" },
    {'2', ":/gsmr_icons/GSMRText/30-02.png" },
    {'3', ":/gsmr_icons/GSMRText/30-03.png" },
    {'4', ":/gsmr_icons/GSMRText/30-04.png" },
    {'5', ":/gsmr_icons/GSMRText/30-05.png" },
    {'6', ":/gsmr_icons/GSMRText/30-06.png" },
    {'7', ":/gsmr_icons/GSMRText/30-07.png" },
    {'8', ":/gsmr_icons/GSMRText/30-08.png" },
    {'9', ":/gsmr_icons/GSMRText/30-09.png" },

    {'@', ":/gsmr_icons/GSMRText/40-00.png" },
    {'J', ":/gsmr_icons/GSMRText/40-0A.png" },
    {'K', ":/gsmr_icons/GSMRText/40-0B.png" },
    {'L', ":/gsmr_icons/GSMRText/40-0C.png" },
    {'M', ":/gsmr_icons/GSMRText/40-0D.png" },
    {'N', ":/gsmr_icons/GSMRText/40-0E.png" },
    {'O', ":/gsmr_icons/GSMRText/40-0F.png" },
    {'A', ":/gsmr_icons/GSMRText/40-01.png" },
    {'B', ":/gsmr_icons/GSMRText/40-02.png" },
    {'C', ":/gsmr_icons/GSMRText/40-03.png" },
    {'D', ":/gsmr_icons/GSMRText/40-04.png" },
    {'E', ":/gsmr_icons/GSMRText/40-05.png" },
    {'F', ":/gsmr_icons/GSMRText/40-06.png" },
    {'G', ":/gsmr_icons/GSMRText/40-07.png" },
    {'H', ":/gsmr_icons/GSMRText/40-08.png" },
    {'I', ":/gsmr_icons/GSMRText/40-09.png" },

    {'P', ":/gsmr_icons/GSMRText/50-00.png" },
    {'Z', ":/gsmr_icons/GSMRText/50-0A.png" },
    {'[', ":/gsmr_icons/GSMRText/50-0B.png" },
    {']', ":/gsmr_icons/GSMRText/50-0D.png" },
    {'^', ":/gsmr_icons/GSMRText/50-0E.png" },
    {'_', ":/gsmr_icons/GSMRText/50-0F.png" },
    {'Q', ":/gsmr_icons/GSMRText/50-01.png" },
    {'R', ":/gsmr_icons/GSMRText/50-02.png" },
    {'S', ":/gsmr_icons/GSMRText/50-03.png" },
    {'T', ":/gsmr_icons/GSMRText/50-04.png" },
    {'U', ":/gsmr_icons/GSMRText/50-05.png" },
    {'V', ":/gsmr_icons/GSMRText/50-06.png" },
    {'W', ":/gsmr_icons/GSMRText/50-07.png" },
    {'X', ":/gsmr_icons/GSMRText/50-08.png" },
    {'Y', ":/gsmr_icons/GSMRText/50-09.png" },

    {'`', ":/gsmr_icons/GSMRText/60-00.png" },
    {'j', ":/gsmr_icons/GSMRText/60-0A.png" },
    {'k', ":/gsmr_icons/GSMRText/60-0B.png" },
    {'l', ":/gsmr_icons/GSMRText/60-0C.png" },
    {'m', ":/gsmr_icons/GSMRText/60-0D.png" },
    {'n', ":/gsmr_icons/GSMRText/60-0E.png" },
    {'o', ":/gsmr_icons/GSMRText/60-0F.png" },
    {'a', ":/gsmr_icons/GSMRText/60-01.png" },
    {'b', ":/gsmr_icons/GSMRText/60-02.png" },
    {'c', ":/gsmr_icons/GSMRText/60-03.png" },
    {'d', ":/gsmr_icons/GSMRText/60-04.png" },
    {'e', ":/gsmr_icons/GSMRText/60-05.png" },
    {'f', ":/gsmr_icons/GSMRText/60-06.png" },
    {'g', ":/gsmr_icons/GSMRText/60-07.png" },
    {'h', ":/gsmr_icons/GSMRText/60-08.png" },
    {'i', ":/gsmr_icons/GSMRText/60-09.png" },

    {'p', ":/gsmr_icons/GSMRText/70-00.png" },
    {'z', ":/gsmr_icons/GSMRText/70-0A.png" },
    {'{', ":/gsmr_icons/GSMRText/70-0B.png" },
    {'}', ":/gsmr_icons/GSMRText/70-0D.png" },
    {'*', ":/gsmr_icons/GSMRText/70-0E.png" },
    {0x7F, ":/gsmr_icons/GSMRText/70-0F.png" },
    {'q', ":/gsmr_icons/GSMRText/70-01.png" },
    {'r', ":/gsmr_icons/GSMRText/70-02.png" },
    {'s', ":/gsmr_icons/GSMRText/70-03.png" },
    {'t', ":/gsmr_icons/GSMRText/70-04.png" },
    {'u', ":/gsmr_icons/GSMRText/70-05.png" },
    {'v', ":/gsmr_icons/GSMRText/70-06.png" },
    {'w', ":/gsmr_icons/GSMRText/70-07.png" },
    {'x', ":/gsmr_icons/GSMRText/70-08.png" },
    {'y', ":/gsmr_icons/GSMRText/70-09.png" },
};

std::unordered_map<char, QPixmap>
buildSymbolPixmapRepo(QSize pixmapSize)
{
    std::unordered_map<char, QPixmap> map;

    for (auto const&[symbol, path] : symbolPixmapRepo)
    {
        QPixmap pixmap(path);
        if (pixmap.size() != pixmapSize)
        {
            pixmap = pixmap.scaled(pixmapSize,
                Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        }

        map.try_emplace(symbol, std::move(pixmap));
    }

    return map;
}
}

GsmrDisplayWidget::GsmrDisplayWidget(QWidget* parent)
    : QFrame(parent)
    , m_pixmapRepo(buildSymbolPixmapRepo(m_symbolSize))
{
}

void GsmrDisplayWidget::setText(QString const& str)
{
    m_text = str;
    update();
}

void
GsmrDisplayWidget::paintEvent(QPaintEvent* event)
{
    QFrame::paintEvent(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(QPen(QColor(0x05278F), 1.0));
    painter.setBrush(QBrush(QColor(0x1333B4), Qt::Dense2Pattern));

    for (int idx = 0; idx < m_text.size(); ++idx)
    {
        static const int hSpace = 4;
        static const int vSpace = 5;
        static const int symbolsPerRow = 20;

        int const x = idx % symbolsPerRow;
        int const y = idx / symbolsPerRow;

        QRect rect(QPoint(0, 0), m_symbolSize);
        rect.moveTopLeft(QPoint(x * m_cellSize.width(), y * m_cellSize.height()));
        painter.drawRect(rect);

        auto it = m_pixmapRepo.find(m_text[idx].toLatin1());
        if (it != m_pixmapRepo.end())
        {
            painter.drawPixmap(rect.topLeft(), it->second);
        }
    }
}
