//**************************************************************
//
//           Copyright (c) 2012 - 2013 by Gunther Lukat
//
//
//    This program is free software; you can redistribute it and/or modify
//    it under the terms of the GNU General Public License as published by
//    the Free Software Foundation; either version 2 of the License, or
//    (at your option) any later version.
//
//    This program is distributed in the hope that it will be useful,
//    but WITHOUT ANY WARRANTY; without even the implied warranty of
//    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//    GNU General Public License for more details.
//
//    You should have received a copy of the GNU General Public License
//    along with this program; if not, write to the Free Software
//    Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307
//    USA or visit their web site at www.gnu.org .
//**************************************************************

#include "CustomRubberBand.h"

CustomRubberBand::CustomRubberBand(int shapestyle, QPoint orig, QPoint size)
{
   style = shapestyle;
   a = orig;
   b = size;
}

void CustomRubberBand::paint(QPainter *painter, const QStyleOptionGraphicsItem *item, QWidget *widget)
{


    QBrush brush(Qt::gray);
    painter->setOpacity(0.2);
    painter->setPen(Qt::red);
    painter->setBrush(brush);
    painter->drawRect(QRectF(a,b));




}

QRectF CustomRubberBand::boundingRect() const
{
    return QRectF(a,b);
}
QPainterPath CustomRubberBand::shape() const
{
    QPainterPath P;
    P.addRect(QRectF(a,b));
    return P;
}

void CustomRubberBand::resize(QPoint newpoint)
{   prepareGeometryChange();
    b = newpoint;
    update();
}
