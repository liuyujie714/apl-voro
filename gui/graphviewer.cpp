#include "gui/graphviewer.h"

graphViewer::graphViewer(QWidget *parent)
    : QGraphicsView(parent)
{
    linecolor = Qt::black;
    bgcolor = Qt::white;
    selectcolor = Qt::lightGray;
    gridcolor = Qt::darkGray;
    gridspace = 1;
    framenum = 0;
    gridsel = 0;
    actualframenum = 0;

    useglobalminthick=0;
    useglobalmaxthick=0;
    useglobalminarea =0;
    useglobalmaxarea =0;

    setRenderHint(QPainter::Antialiasing, true);

    setOptimizationFlags(QGraphicsView::DontSavePainterState);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    setBackgroundBrush(bgcolor);
    setInteractive(true);
    thescene = new QGraphicsScene;
    setScene(thescene);

    rubbing = false;
    scale(1, -1);

    legend = new QWidget(this);
    QVBoxLayout *legend_layout = new QVBoxLayout();
    max_legend_value = new QLabel("");
    min_legend_value = new QLabel("");

    scale_markings = new QLabel(this);
    scale_markings->setPixmap(QPixmap(":img/scale_markings.png"));
    scale_markings->setStyleSheet(colorGradients.current_gradient());

    legend_layout->addWidget(max_legend_value);
    legend_layout->addWidget(scale_markings);
    legend_layout->addWidget(min_legend_value);
    legend->setLayout(legend_layout);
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
   if (event->buttons() == Qt::LeftButton)
   {
       QPoint ab = mapToScene(event->pos()).toPoint();
       if(rubberband)
           rubberband->resize(ab);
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

        foreach (QGraphicsItem *item, scene()->items(selectionArea))
        {
            if (item->flags() & QGraphicsItem::ItemIsSelectable)
                item->setSelected(true);
        }

        rubbing = false;
        rubberband->hide();
        scene()->blockSignals(false);
        emit rubbingended();
    }
    QGraphicsView::mouseReleaseEvent(event);
}


void graphViewer::wheelEvent(QWheelEvent *event)
{
    QPointF pointBeforeScale(mapToScene(event->pos()));
    QPointF screenCenter = GetCenter();
    double scaleFactor = 1.2;
    if(event->delta() > 0) // Zoom in
        scale(scaleFactor, scaleFactor);
    else  // Zooming out
        scale(1.0 / scaleFactor, 1.0 / scaleFactor);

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

    if(bounds.contains(centerPoint))
        CurrentCenterPoint = centerPoint;
    else
    {
        if(visibleArea.contains(sceneBounds))
            CurrentCenterPoint = sceneBounds.center();
        else
        {
            CurrentCenterPoint = centerPoint;
            if(centerPoint.x() > bounds.x() + bounds.width())
                CurrentCenterPoint.setX(bounds.x() + bounds.width());
            else if(centerPoint.x() < bounds.x())
                CurrentCenterPoint.setX(bounds.x());

            if(centerPoint.y() > bounds.y() + bounds.height())
                CurrentCenterPoint.setY(bounds.y() + bounds.height());
            else if(centerPoint.y() < bounds.y())
                CurrentCenterPoint.setY(bounds.y());
        }
    }
    centerOn(CurrentCenterPoint);
}


QPointF graphViewer::GetCenter()
{
    return CurrentCenterPoint;
}

void graphViewer::toggleAntialiasing(bool checked)
{
    if (checked == true)
        setRenderHint(QPainter::Antialiasing,true);
    else
        setRenderHint(QPainter::Antialiasing,false);
}


void graphViewer::showgrid()
{
    if(gridsel == 1)
    {
        if(lines.size()==0)
        {
            QPen grid_pen = QPen(QBrush(gridcolor), 0.3);
            QPointF topLeft = mapToScene(0, 0);
            QPointF bottomRight = mapToScene (this->width(), this->height());

            QRectF rect = QRectF (topLeft, bottomRight);
            const int gridSize = gridspace*10;

            qreal left = qRound(rect.left()) - (qRound(rect.left()) % gridSize);
            qreal top = qRound(rect.top()) - (qRound(rect.top()) % gridSize);

            for (qreal x = left; x < rect.right(); x += gridSize)
            {
                QGraphicsLineItem *line = new QGraphicsLineItem(
                            QLineF(x, rect.top(), x, rect.bottom()));
                line->setPen(grid_pen);
                scene()->addItem(line);
                lines.push_back(line);
            }
            int i = 0;
            for (qreal y = top; y < rect.bottom(); y += gridSize)
            {
                QGraphicsLineItem *line = new QGraphicsLineItem(
                            QLineF(rect.left(), y, rect.right(), y));
                line->setPen(grid_pen);
                scene()->addItem(line);
                lines.push_back(line);
                i++;
                if (i > 100)
                    break;
            }
        }
        else
        {
            for(int i = 0 ; i < lines.size(); i++)
                lines[i]->show();
        }
    }
    else
    {
        if(lines.size() != 0)
        {
            for(int i = 0 ; i < lines.size(); i++)
                lines[i]->hide();
        }
    }
}


void graphViewer::updateGrid()
{
    if(lines.size()==0)
        showgrid();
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


void graphViewer::show_legend(int method)
{
    if (legendselect)
        legend->show();
    else
    {
        legend->hide();
        return;
    }
    updatelegend(method);
}


void graphViewer::updatelegend(int method)
{
    double minv = 0;
    double maxv = 0;

    switch (method) {
    case 2: // area
        maxv = maxarea;
        minv = minarea;
        break;
    case 3: // neighbours
        maxv = 12;
        minv = 3;
        break;
    case 4: // thickness
        maxv = maxthick;
        minv = minthick;
        break;
    }

    QString bbound;
    bbound.setNum(minv, 'g', 2);
    QString abound;
    abound.setNum(maxv, 'g', 2);
    min_legend_value->setText(bbound);
    max_legend_value->setText(abound);
    scale_markings->setStyleSheet(colorGradients.current_gradient());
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
    QList<QGraphicsItem *>::Iterator it;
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
    QList<QGraphicsItem *>::Iterator it;
    for ( it = list.begin(); it != list.end(); ++it )
    {
        if ( *it )
        {
            scene()->removeItem(*it);
            delete *it;
        }
    }
    scenes.clear();
    scene()->clear();

    labellist.clear();
    return true;
}


void  graphViewer::SetColors(double globalmaxarea,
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
                             bool useglobmaxThick)
{
    if(useglobmaxArea)
        maxarea = globalmaxarea;
    else
        maxarea = _maxarea;

    if(useglobminArea)
        minarea = globalminarea;
    else
        minarea = _minarea;

    if(useglobmaxThick)
        maxthick = globalmaxthick;
    else
        maxthick = _maxthick;

    if(useglobminThick)
        minthick = globalminthick;
    else
        minthick = _minthick;
}
