#ifndef VCELL_H
#define VCELL_H

#include <QColor>
#include <QBrush>
#include <QPainter>
#include <QStyle>
#include <QStyleOptionGraphicsItem>
#include <QGraphicsItem>
#include "coredata/atom.h"


/*!
 \brief

*/
class Vcell : public QGraphicsPolygonItem
{

/*!
 \brief

*/
    enum { Type = 70000 };


    /*!
     \brief

     \return int
    */
    int type() const
    {
    return Type;
    }
public:


/*!
 \brief

 \param pcolor
 \param color
 \param ccolor
 \param cell
*/
    Vcell(const QColor &pcolor,const QColor &color,const QColor &ccolor, Atom *cell);
     QColor brushcolor,pencolor,cellcolor; /**< TODO */ /*!< TODO */


    /*!
     \brief

     \return QPainterPath
    */
    QPainterPath shape() const;

    /*!
     \brief

     \return QRectF
    */
    QRectF boundingRect() const;

    /*!
     \brief

     \param painter
     \param item
     \param widget
    */
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *item, QWidget *widget);
    int selectionflag; /**< TODO */ /*!< TODO */
    QPolygonF stuff; /**< TODO */ /*!< TODO */

    /*!
     \brief

     \param cell
    */
    void changedat(Atom *cell);
    Atom *a; /**< TODO */ /*!< TODO */
private:
    double x, y; /**< TODO */ /*!< TODO */


};

#endif
