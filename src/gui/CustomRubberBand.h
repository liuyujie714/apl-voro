#ifndef CUSTOMRUBBERBAND_H
#define CUSTOMRUBBERBAND_H
#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include <QGraphicsItem>


class CustomRubberBand : public QGraphicsItem
{
public:
    CustomRubberBand(int shapestyle,QPoint orig, QPoint size);
    QPainterPath shape() const;
    QRectF boundingRect() const;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *item, QWidget *widget);
    void resize(QPoint newpoint);
    private:
    int style;
    QPoint a, b;
};
#endif // CUSTOMRUBBERBAND_H
