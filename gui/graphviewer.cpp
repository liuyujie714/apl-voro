#include "gui/graphviewer.h"
#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include <qmath.h>
#include "coredata/membran.h"
#include "coredata/atom.h"
#include "gui/graphicobjects/vcell.h"
#include <omp.h>
#include <QtAlgorithms>
#include <algorithm>
#include <QPair>
#include <QGLWidget>
#include <QDebug>
#include "gui/datamodels/treecellmodell.h"


graphViewer::graphViewer(QWidget *parent)
    : QGraphicsView(parent)
{

    linecolor = Qt::black;
    bgcolor = Qt::white;
    selectcolor = Qt::lightGray;
    gridcolor = Qt::darkGray;
    gridspace = 1;
    framenum = 0;
    gridsel =0;
    actualframenum = 0;

    useglobalminthick=0;
    useglobalmaxthick=0;
    useglobalminarea =0;
    useglobalmaxarea =0;


    setRenderHint(QPainter::Antialiasing, false);
   // setDragMode(QGraphicsView::RubberBandDrag);

    setOptimizationFlags(QGraphicsView::DontSavePainterState);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    setBackgroundBrush(bgcolor);
    setInteractive(true);
    setupMatrix();
    thescene = new QGraphicsScene;
    setScene(thescene);
    leg = new Legend(0.0, 0.0, scene()->sceneRect(),linecolor);
#if QT_VERSION >= 0x050000
    //leg->settransformOriginPoint(1,-1);
#else
   leg->scale(1,-1);
#endif

     scene()->addItem(leg);
     leg->hide();

}

void graphViewer::setupMatrix()
{
    QMatrix matrix;
    matrix.scale(1.0,-1.0);
    setMatrix(matrix);

}

void graphViewer::mousePressEvent(QMouseEvent *event)
{
    startPoint = mapToScene((event->pos())).toPoint();
    QGraphicsView::mousePressEvent(event);

    if (event->buttons() & Qt::LeftButton)
    {

        rubberband = new CustomRubberBand(0,startPoint,startPoint);

         scene()->addItem(rubberband);

         rubbing = true;





    }



}

void graphViewer::mouseMoveEvent(QMouseEvent* event) {
   if (event->buttons() == Qt::LeftButton) {

    QPoint ab = mapToScene(event->pos()).toPoint();
    //ab.ry()*=-1;
    if(rubberband)
            rubberband->resize(ab);
    else
        return;
    //scene()->addItem(rubberband);

}

}
void graphViewer::mouseReleaseEvent(QMouseEvent *event)
{
    if(rubbing)
    {
        scene()->blockSignals(true);
        QPainterPath selectionArea;
                    selectionArea.addRect((rubberband->boundingRect()));
                    selectionArea.closeSubpath();

                            foreach (QGraphicsItem *item, scene()->items(selectionArea)) {
                           if (item->flags() & QGraphicsItem::ItemIsSelectable) {

                               item->setSelected(true);
                           }
                       }

        rubbing = false;
        rubberband->hide();
        scene()->blockSignals(false);
        emit rubbingended();//  selectionChanged();



}
    QGraphicsView::mouseReleaseEvent(event);
}


void graphViewer::wheelEvent(QWheelEvent *event)
{

   QPointF pointBeforeScale(mapToScene(event->pos()));
    QPointF screenCenter = GetCenter();
    double scaleFactor = 1.2;
    if(event->delta() > 0) {
        //Zoom in
        scale(scaleFactor, scaleFactor);

    } else
    {
        //Zooming out
        scale(1.0/scaleFactor, 1.0/scaleFactor);

    }

    QPointF pointAfterScale(mapToScene(event->pos()));
    QPointF offset = pointBeforeScale - pointAfterScale;
    QPointF newCenter = screenCenter + offset;
    SetCenter(newCenter);
    updateGrid();

}

void graphViewer::SetCenter(const QPointF& centerPoint)
{
    QRectF visibleArea = mapToScene(rect()).boundingRect();

    QRectF sceneBounds = sceneRect();

    double boundX = visibleArea.width() / 2.0;
    double boundY = visibleArea.height() / 2.0;
    double boundWidth = sceneBounds.width() - 2.0 * boundX;
    double boundHeight = sceneBounds.height() - 2.0 * boundY;

    QRectF bounds(boundX, boundY, boundWidth, boundHeight);

    if(bounds.contains(centerPoint)) {

        CurrentCenterPoint = centerPoint;
    } else {

        if(visibleArea.contains(sceneBounds)) {
            CurrentCenterPoint = sceneBounds.center();
        } else {

            CurrentCenterPoint = centerPoint;
            if(centerPoint.x() > bounds.x() + bounds.width()) {
                CurrentCenterPoint.setX(bounds.x() + bounds.width());
            } else if(centerPoint.x() < bounds.x()) {
                CurrentCenterPoint.setX(bounds.x());
            }

            if(centerPoint.y() > bounds.y() + bounds.height()) {
                CurrentCenterPoint.setY(bounds.y() + bounds.height());
            } else if(centerPoint.y() < bounds.y()) {
                CurrentCenterPoint.setY(bounds.y());
            }

        }
    }

   centerOn(CurrentCenterPoint);
}

QPointF graphViewer::GetCenter()
{
    return CurrentCenterPoint;
}

void graphViewer::toggleAntialiasing(bool checked)
{  if (checked == true)
    {
   setRenderHint(QPainter::Antialiasing,true);
    }
    else
    {
   setRenderHint(QPainter::Antialiasing,false);
    }


}







void graphViewer::showgrid()
{


    if(gridsel == 1)
    {
        if(lines.size()==0)
        {
        QPen pen(Qt::lightGray);
        QPointF topLeft = mapToScene (0, 0);
                QPointF bottomRight = mapToScene (this->width(), this->height());



        QRectF rect = QRectF (topLeft, bottomRight);


        const int gridSize = gridspace*10;

        qreal left = qRound(rect.left()) - (qRound(rect.left()) % gridSize);
        qreal top = qRound(rect.top()) - (qRound(rect.top()) % gridSize);



        for (qreal x = left; x < rect.right(); x += gridSize)
            {
                 QGraphicsLineItem *line = new QGraphicsLineItem(QLineF(x, rect.top(), x, rect.bottom()));
                 line->setPen(gridcolor);
                 scene()->addItem(line);
                lines.push_back(line);
              }

        for (qreal y = top; y > rect.bottom(); y -= gridSize)
           {
            QGraphicsLineItem *line = new QGraphicsLineItem(QLineF(rect.left(), y, rect.right(), y));
           line->setPen(gridcolor);
            scene()->addItem(line);
            lines.push_back(line);
           }

        }

        else
        {
            for(int i = 0 ; i < lines.size(); i++)
            {
                lines[i]->show();

            }
        }



  }else
    {
        if(lines.size() != 0)
        {
            for(int i = 0 ; i < lines.size(); i++)
            {
                lines[i]->hide();

            }

        }
    }
}

void graphViewer::updateGrid()
{
    if(lines.size()==0)
    {
        showgrid();
    }
    else
    {
        for (int i = 0 ; i < lines.size(); i++)
        {
            lines[i]->hide();
            delete lines[i];

        }
        lines.clear();
        showgrid();
    }
}


void graphViewer::showlegend(int method)
  {

    double minv = 0;
    double maxv = 0;

   if(legendselect == 1)
    {
       if(thelegendlist.size()==0)
       {
         QRectF rectangle = scene()->sceneRect();



           if(method == 2)//area
           {
           maxv = maxarea;
           minv =minarea;
            }
           if(method == 3)//neighbours
             {
              maxv =12;
              minv = 3;
              }
           if(method == 4)//thickness
           {
            maxv = maxthick;
            minv = minthick;
             }

         QString  bbound;

         bbound.setNum(minv,'g',2);
         QString abound;
         abound.setNum(maxv,'g',2);




        QPointF tl(rectangle.x()-20,rectangle.y());
        QSize s(10,rectangle.height());
        QRectF myrect = QRectF(tl,s);

        QLinearGradient gradient(myrect.topLeft(), myrect.bottomLeft());
        gradient.setColorAt(0.0, Qt::blue);
        gradient.setColorAt(0.25, Qt::cyan);
        gradient.setColorAt(0.5, Qt::green);
        gradient.setColorAt(0.75, Qt::yellow);
        gradient.setColorAt(1.0, Qt::red);

/*
   QPainterPath path;
    path.addRect(myrect);

    path.moveTo(myrect.topLeft().x(), myrect.topLeft().y());
    path.lineTo(myrect.topLeft().x()-5,myrect.topLeft().y());
    path.moveTo(myrect.bottomLeft().x(), myrect.bottomLeft().y());
    path.lineTo(myrect.bottomLeft().x()-5,myrect.bottomLeft().y());
    path.moveTo(myrect.bottomLeft().x(), myrect.topLeft().y()+myrect.height()/2);
    path.lineTo(myrect.bottomLeft().x()-5, myrect.topLeft().y()+myrect.height()/2);

*/

   // painter->fillRect(myrect,gradient);
     QGraphicsRectItem *thelegend = new QGraphicsRectItem(myrect);

      thelegend->setBrush(gradient);
      scene()->addItem(thelegend);
      thelegendlist.push_back(thelegend);


 //  scene()->addPath(path);
//    scene()->setFont(QFont("Arial", 6));
    QGraphicsTextItem *t1 = new QGraphicsTextItem(abound);
    //t1->setPos(myrect.x()-25,myrect.y()+15);
    t1->setPos(myrect.x()-35,myrect.bottom()+10);

    QGraphicsTextItem *t2 = new QGraphicsTextItem(bbound);
    t2->setPos(myrect.x()-35,myrect.y()+15);

    scene()->addItem(t1);
    scene()->addItem(t2);
#if QT_VERSION >= 0x050000
    //t1->scale(1,-1);
#else
  t1->scale(1,-1);
#endif

    labellist.push_back(t1);
#if QT_VERSION >= 0x050000
    //t2->scale(1,-1);
#else
  t2->scale(1,-1);
#endif
   labellist.push_back(t2);

      }
       else
        {
           for(int i = 0 ; i < thelegendlist.size(); i++)
           {
               thelegendlist[i]->hide();
               labellist[i]->hide();
                labellist[i+1]->hide();

               delete thelegendlist[i];
               delete labellist[i];
                delete labellist[i+1];

           }
           thelegendlist.clear();
           labellist.clear();
           showlegend(method);

           }

    }
   else
   {
       for(int i = 0 ; i < thelegendlist.size(); i++)
       {
           thelegendlist[i]->hide();
           labellist[i]->hide();
            labellist[i+1]->hide();

       }


   }
}


void graphViewer::updatelegend(int method)
  {
    if(thelegendlist.size()==0)
    {
        showlegend(method);
    }
    else
    {
        for (int i = 0 ; i < thelegendlist.size(); i++)
        {
            thelegendlist[i]->hide();
            labellist[i]->hide();
             labellist[i+1]->hide();
            delete thelegendlist[i];
            delete labellist[i];
             delete labellist[i+1];
        }
        thelegendlist.clear();
        labellist.clear();
        showlegend(method);
    }
}


void graphViewer::setselect(int number)
{

    QList<QGraphicsItem*> items = scene()->items();
    int x = items.size();

    for(int i = 0; i< x; i++)
    {

        if(items[i]->data(0)==number)
        {

            items[i]->setSelected(true);
            return;
        }
    }


}
void graphViewer::setunselect(int number)
{
    QList<QGraphicsItem*> items = scene()->items();
    int x = items.size();
    for(int i = 0; i< x; i++)
    {

        if(items[i]->data(0)==number)
        {

           items[i]->setSelected(false);
           return;

        }



    }
}

void graphViewer::clearScene()
{
    QList<QGraphicsItem *> list = scene()->items();
    QList<QGraphicsItem *>::Iterator it;// = list.begin();
    for ( it = list.begin(); it != list.end(); ++it )
    {
            if ( *it )
            {
                    scene()->removeItem(*it);
                    delete *it;
            }
    }
    scenes.clear();
    framenum = 0;
    actualframenum = 0;
}
bool graphViewer::clear()
{
    QList<QGraphicsItem *> list = scene()->items();
    QList<QGraphicsItem *>::Iterator it;// = list.begin();
    for ( it = list.begin(); it != list.end(); ++it )
    {
            if ( *it )
            {
                    scene()->removeItem(*it);
                    delete *it;
            }
    }
    scenes.clear();
    //contenthash.clear();
    scene()->clear();
    framenum = 0;
    actualframenum = 0;
    return true;

}

void graphViewer::setMColor(double distoff, int *rgb)
{

       int val = distoff/256;
     //  qDebug()<<val;
        if(val < 1)
           {
              //int val2= 256-distoff;
              rgb[0]=0; rgb[1]= distoff; rgb[2]= 255;
           }
       if(val == 1)
       {
           int val2= distoff - 256;
           rgb[0]=0; rgb[1]= 255; rgb[2]= 255-val2;
       }
      else if(val == 2)
       {
           int val2= distoff - 512;
           rgb[0]=val2; rgb[1]= 255; rgb[2]= 0;
       }
      else if(val == 3)
       {
           int val2= distoff - 768;
           rgb[0]=255; rgb[1]= 255-val2; rgb[2]= 0;
       }
     else  if(val == 4)
       {
           //int val2= distoff - 1024;
           rgb[0]=255; rgb[1]=0; rgb[2]= 0;
       }
       /*


       if (distoff <0)
        {rgb[0]=0; rgb[1]= 0; rgb[2]= 255;}
       else if(distoff < 255 && distoff > 0)
        {rgb[0]=0; rgb[1]= distoff; rgb[2]= 255;}

        else if(distoff >= 255 && distoff < 510)
            {rgb[0]=0; rgb[1]= 255; rgb[2]= 510-distoff;}
                   //color =QColor(0,255,510-distoff);

        else if(distoff >= 510 && distoff < 765)
                       {rgb[0]=distoff-510; rgb[1]= 255; rgb[2]= 0;}

        else if(distoff >=765 && distoff < 1020 )
                       {rgb[0]=255; rgb[1]= 1020-distoff; rgb[2]= 0;}

        else if(distoff >= 1020)
                      {rgb[0]=255; rgb[1]= 0; rgb[2]= 0;}
           // color = QColor(255,0,0);
           */

}

double graphViewer::interpColor(double minv, double maxv, double val)
{
    int fmin = 0;
    int fmax = 1024;

    return (0 + ( (fmax-fmin) / (maxv-minv) ) * (val-minv) );

}

void  graphViewer::SetColors(double globalmaxarea, double globalminarea, double _maxarea, double _minarea, double globalmaxthick, double globalminthick, double _maxthick, double _minthick, bool useglobminArea, bool useglobmaxArea, bool useglobminThick, bool useglobmaxThick)
{



    if(useglobmaxArea)
    {
        maxarea = globalmaxarea;
    }
    else
    {
        maxarea = _maxarea;
    }
    if(useglobminArea)
    {
        minarea = globalminarea;
    }
     else
    {
      minarea = _minarea;
    }

    if(useglobmaxThick)
    {
        maxthick = globalmaxthick;
    }
    else
    {
        maxthick = _maxthick;
    }
    if(useglobminThick)
    {
        minthick = globalminthick;
    }
     else
    {
      minthick = _minthick;
    }

}


