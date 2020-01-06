#ifndef CUSTOMRUBBERBAND_H
#define CUSTOMRUBBERBAND_H
#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include <QGraphicsItem>


/*!
 \brief

*/
class CustomRubberBand : public QGraphicsItem
{
public:

/*!
 \brief

 \param shapestyle
 \param orig
 \param size
*/
CustomRubberBand(int shapestyle,QPoint orig, QPoint size);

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

/*!
 \brief

 \param newpoint
*/
void resize(QPoint newpoint);
private:
int style;  /*!< TODO */
QPoint a, b; /*!< TODO */

};
#endif // CUSTOMRUBBERBAND_H
