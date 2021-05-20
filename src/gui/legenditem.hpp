#ifndef LEGENDITEM_HPP
#define LEGENDITEM_HPP

#include <QtWidgets>

class LegendItem : QGraphicsItem
{
public:
    LegendItem(QGraphicsItem *parent = nullptr);
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = Q_NULLPTR) override;
    QRectF boundingRect() const override;
};

#endif // LEGENDITEM_HPP
