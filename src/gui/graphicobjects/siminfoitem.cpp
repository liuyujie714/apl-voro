#include "siminfoitem.hpp"

SimInfoItem::SimInfoItem(QString name) : QGraphicsSimpleTextItem()
{
    setZValue(3);
    scale_factor = 1;
    leaflet = "upside";
    time = 0;
    average_apl = 0;
    average_thickness = 0;
    frame = 0;
    zoom = 1;
    setTransform(QTransform(scale_factor, 0, 0, -scale_factor, 0, 0));
    QString voro_info = QString("%1\nTime: %2 ns\nFrame: %3\nAverage APL: %4\nAverage Thickness: %5")
            .arg(name).arg(time / 1000).arg(frame).arg(average_apl, 0, 'f', 3).arg(average_thickness, 0, 'f', 3);
    setText(voro_info);
}


void SimInfoItem::paint(QPainter *painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
{
    painter->setPen(QPen(QColor(255, 255, 255, 200)));
    painter->setBrush(QBrush(QColor(255, 255, 255, 200)));
    painter->drawRect(boundingRect());
    painter->setPen(QPen(Qt::black));
    QGraphicsSimpleTextItem::paint(painter, option, widget);
}
