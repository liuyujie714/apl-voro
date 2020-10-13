#ifndef LEGEND_H
#define LEGEND_H
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include <QGraphicsItem>
#include <QtGui/QColor>
#include <QtGui>
#include <qglobal.h>
#include <QTextItem>
/**
 * @brief
 *
 */
/*!
 \brief

*/
class Legend : public QGraphicsItem
{

public:
/**
 * @brief
 *
 * @param a
 * @param b
 * @param rect
 * @param lc
 */
/*!
 \brief

 \param a
 \param b
 \param rect
 \param lc
*/
    Legend(double a, double b, QRectF rect, QColor lc);

   // QPainterPath shape() const;
   // QRectF boundingRect() const;
    /**
     * @brief
     *
     * @param painter
     * @param
     * @param widget
     */
    /*!
     \brief

     \param painter
     \param
     \param widget
    */
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *widget);

    /**
     * @brief
     *
     * @param a
     * @param b
     * @param rect
     */
    /*!
     \brief

     \param a
     \param b
     \param rect
    */
    void changedat(double a , double b, QRectF rect);

    /**
     * @brief
     *
     * @return QRectF
     */
    /*!
     \brief

     \return QRectF
    */
    QRectF boundingRect() const;
    QString abound, bbound, mid; /**< TODO */ /*!< TODO */
    QRectF rectangle,myrect; /**< TODO */ /*!< TODO */
    QColor linecolor; /**< TODO */ /*!< TODO */
private:

};

#endif // LEGEND_H
