#include "legenditem.hpp"

LegendItem::LegendItem(QGraphicsItem *parent) : QGraphicsItem(parent)
{

}


void LegendItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    painter->setPen(Qt::black);
    painter->drawRect(QRect(10, 10, 40, 100));
    painter->drawPixmap(10, 10, QPixmap(":img/scale_markings.png"));
    painter->drawText(10, 10, QString("Argh"));
    painter->drawText(10, 50, QString("Blergh"));


    QTransform t(1, 0, -1, 0, 0, 0);
    this->setTransform(t);
}


QRectF LegendItem::boundingRect() const
{
    return QRectF(10, 10, 40, 100);
}
