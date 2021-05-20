#ifndef LEGEND_H
#define LEGEND_H
#include <QtWidgets>
#include "gui/colorgradients.hpp"


class Legend : public QGraphicsItem
{
public:
    Legend(double low_bound, double upper_bound);
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *widget) override;
    QRectF boundingRect() const override;
    void changedat(double a , double b);

private:
    QString low_bound, upper_bound;
    QRectF myrect;
    QLinearGradient _legend_gradient;

};

#endif // LEGEND_H
