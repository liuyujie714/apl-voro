#ifndef GRAPHVIEWER_H
#define GRAPHVIEWER_H
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QtGui>
#include <QHash>
#include "coredata/atom.h"
#include "coredata/membran.h"
#include "gui/graphicobjects/vcell.h"
#include "gui/CustomRubberBand.h"
#include "gui/datamodels/treecellmodell.h"
#include "gui/graphicobjects/legend.h"
#include "colorgradients.hpp"

/*!
 \brief

*/
class graphViewer : public QGraphicsView
{
    Q_OBJECT

public:

/*!
 \brief

 \param parent
*/
      graphViewer(QWidget *parent = 0);

      /*!
       \brief

       \param checked
      */
      void toggleAntialiasing(bool checked);

      /*!
       \brief

       \param a
      */
      void toggleBeats(bool a);
      QHash <int,Layer* > scenes; /*!< TODO */
      TreeCellModell *treeCell; /**< TODO */ /*!< TODO */

      int actualframenum; /*!< TODO */
      int gridsel; /*!< TODO */
      int gridspace; /*!< TODO */
      double minarea,
             minthick,
             maxarea,
             maxthick,
             globalminarea,
             globalminthick,
             globalmaxarea,
             globalmaxthick;  /*!< TODO */

      int useglobalminthick, useglobalmaxthick, useglobalminarea, useglobalmaxarea;/*!< TODO */

      bool rubbing;  /*!< TODO */
      double xmin,xmax; /*!< TODO */
      bool legendselect;  /*!< TODO */

      /*!
       \brief

      */
      void showgrid();


      /*!
       \brief

       \param globalmaxarea
       \param globalminarea
       \param _maxarea
       \param _minarea
       \param globalmaxthick
       \param globalminthick
       \param _maxthick
       \param _minthick
       \param useglobminArea
       \param useglobmaxArea
       \param useglobminThick
       \param useglobmaxThick
      */
      void SetColors(double globalmaxarea,
                     double globalminarea,
                     double _maxarea,
                     double _minarea,
                     double globalmaxthick,
                     double globalminthick,
                     double _maxthick,
                     double _minthick,
                     bool useglobminArea,
                     bool useglobmaxArea,
                     bool useglobminThick,
                     bool useglobmaxThick);


      /*!
       \brief

       \param method
      */
      void showlegend(int method);


      /*!
       \brief

       \param method
      */
      void updatelegend(int method);


    QColor linecolor, bgcolor, selectcolor, gridcolor;/*!< TODO */

    QList<int> numbers; /*!< TODO */
    QList <QColor> colorlist;  /*!< TODO */
    QList< QGraphicsRectItem *> thelegendlist;/*!< TODO */
    QGraphicsRectItem *legend;
    QList< QGraphicsTextItem *>labellist; /*!< TODO */

      /*!
       \brief

       \param number
      */
      void setselect(int number);

      /*!
       \brief

       \param number
      */
      void setunselect(int number);

      /*!
       \brief

      */
      void clearScene();

      /*!
       \brief

      */
      void setupMatrix();

      /*!
       \brief

       \return bool
      */
      bool clear();


      /*!
       \brief

      */
      void updateGrid();

private slots:


protected:
    QPointF CurrentCenterPoint; /**< TODO */ /*!< TODO */

    /*!
     \brief

     \param event
    */
    void wheelEvent(QWheelEvent *event);

    /*!
     \brief

     \param event
    */
    void mousePressEvent(QMouseEvent *event);

    /*!
     \brief

     \param event
    */
    void mouseMoveEvent(QMouseEvent* event);

    /*!
     \brief

     \param event
    */
    void mouseReleaseEvent(QMouseEvent *event);

    /*!
     \brief

     \param centerPoint
    */
    void SetCenter(const QPointF& centerPoint);

     QGraphicsScene *thescene; /**< TODO */ /*!< TODO */

    /*!
     \brief

     \return QPointF
    */
    QPointF GetCenter();



    QPoint startPoint;  /*!< TODO */
    CustomRubberBand *rubberband;  /*!< TODO */
    QVector<QGraphicsLineItem*> lines;/*!< TODO */
    int framenum;  /*!< TODO */
    Legend *leg;/*!< TODO */
    double actualthick, actualarea; /**< TODO */ /*!< TODO */

    /*!
     \brief

     \param scaleFactor
    */
    void scaleView(qreal scaleFactor);


signals:

    /*!
     \brief

    */
    void rubbingended();

};
#endif
