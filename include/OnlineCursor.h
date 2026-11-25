#ifndef ONLINECURSOR_H
#define ONLINECURSOR_H

#include <array>

#include <QGraphicsObject>

class OnlineCursor final : public QGraphicsObject
{
    Q_OBJECT

public:
    static inline std::array<QString, 2> cursorFileNames{
        ":/textures/cursors/cursor_pink.png",
        ":/textures/cursors/cursor_green.png" };

    explicit OnlineCursor(std::int8_t playerNum, QGraphicsItem* parent = nullptr);
    ~OnlineCursor() override = default;

protected:
    [[nodiscard]] QRectF boundingRect() const override;

    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
        QWidget* widget = nullptr) override;

private:
    std::int8_t m_playerNum{};
};

#endif //ONLINECURSOR_H