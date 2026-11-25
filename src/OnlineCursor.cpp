#include "Constants.h"
#include "Functions.h"

#include "OnlineCursor.h"

#include <QPainter>

OnlineCursor::OnlineCursor(const std::int8_t playerNum, QGraphicsItem* parent)
    : QGraphicsObject{ parent }
    , m_playerNum{ playerNum }
{
}

QRectF OnlineCursor::boundingRect() const
{
    return QRectF{ 0.0, 0.0, Constants::ONLINE_CURSOR_WIDTH_PX,
        Constants::ONLINE_CURSOR_HEIGHT_PX };
}

void OnlineCursor::paint(QPainter* painter,
    const QStyleOptionGraphicsItem* option, QWidget* widget)
{
    const std::size_t colorIndex{ static_cast<std::size_t>(m_playerNum) };
    painter->drawPixmap(0.0, 0.0, getCachedPixmap(cursorFileNames[colorIndex]));
}