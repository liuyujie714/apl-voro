#include "legend.h"

Legend::Legend(double a, double b, QRectF rect, QColor lc)
{
      bbound.setNum(b);
      abound.setNum(a);

    rectangle = rect;
    linecolor = lc;

}

void Legend::paint(QPainter *painter, const QStyleOptionGraphicsItem* /*unused*/, QWidget* /*unused*/)
{

    painter->setPen(QPen(linecolor, 0.3));


    QPointF tl(rectangle.right(),rectangle.top());
    //QRectF rect;
    //rect.setTopRight(rect.topRight().rx()+10,rect.topRight().ry()+10);
    QSize s(10,rectangle.height()*-1);
    tl.rx() +=10;
    tl.ry() +=10;
   myrect = QRectF(tl,s);
   // QGraphicsRectItem *rrectItem = new QGraphicsRectItem(rect);
   // rrectItem->setPen( QPen( Qt::black, 0.2) );


    QLinearGradient gradient(myrect.topLeft(), myrect.bottomLeft());
    gradient.setColorAt(0.0, Qt::blue);
    gradient.setColorAt(0.25, Qt::cyan);
    gradient.setColorAt(0.5, Qt::green);
    gradient.setColorAt(0.75, Qt::yellow);
    gradient.setColorAt(1.0, Qt::red);

    painter->setBrush( gradient );


    QPainterPath path;
     path.addRect(myrect);

     path.moveTo(myrect.topLeft().x(), myrect.topLeft().y());
     path.lineTo(myrect.topLeft().x()-5,myrect.topLeft().y());
     path.moveTo(myrect.bottomLeft().x(), myrect.bottomLeft().y());
     path.lineTo(myrect.bottomLeft().x()-5,myrect.bottomLeft().y());
     path.moveTo(myrect.bottomLeft().x(), myrect.topLeft().y()+myrect.height()/2);
     path.lineTo(myrect.bottomLeft().x()-5, myrect.topLeft().y()+myrect.height()/2);



     painter->fillRect(myrect,gradient);


     painter->drawPath(path);
     painter->setFont(QFont("Arial", 6));
     painter->drawText(QPointF(tl.x()-12,myrect.bottomRight().y()),abound);
     painter->drawText(QPointF(tl.x()-12,myrect.topLeft().y()),bbound);
     painter->drawText(QPointF(tl.x()-12,myrect.topLeft().y()+myrect.height()/2), mid);


  //  scene()->addItem(lin3);
}

void Legend::changedat(double a , double b, QRectF rect)
{
     prepareGeometryChange();

    bbound.setNum(b);
    abound.setNum(a);

    rectangle = rect;
}

QRectF Legend::boundingRect() const
{
     return myrect;

}
