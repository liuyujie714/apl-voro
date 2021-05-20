#include "gui/graphviewer.h"

graphViewer::graphViewer(core *simulation, QWidget *parent)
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
    scale_factor = 1;
    frame = 0;
    this->simulation = simulation;
    thescene = new QGraphicsScene;
    legend = new QWidget(this);


    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setRenderHint(QPainter::Antialiasing, true);
    setOptimizationFlags(QGraphicsView::DontSavePainterState);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setBackgroundBrush(bgcolor);
    setInteractive(true);
    setScene(thescene);

    rubberband = nullptr;
    rubbing = false;
    setTransform(QTransform(scale_factor, 0, 0, -scale_factor, 0, 0));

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

    QPalette hl_pallete;
    hl_pallete.setColor(QPalette::Window, Qt::white);
    hl_pallete.setColor(QPalette::WindowText, Qt::black);
    hover_label = new QLabel("", this);
    hover_label->setAutoFillBackground(true);
    hover_label->setPalette(hl_pallete);
    hover_label->hide();
    setMouseTracking(true);
    ml = new QGraphicsSimpleTextItem("");
    meta_labels();


//    QGraphicsRectItem *test_rect = new QGraphicsRectItem(0, 0, 100, 200);
//    test_rect->setBrush(QBrush(QColor(255, 255, 0)));
//    scene()->addItem(test_rect);
}


void graphViewer::mousePressEvent(QMouseEvent *event)
{
    startPoint = mapToScene((event->pos())).toPoint();
    QGraphicsView::mousePressEvent(event);

    if (event->buttons() & Qt::LeftButton)
    {
        rubberband = new CustomRubberBand(0, startPoint, startPoint);
        scene()->addItem(rubberband);
        rubbing = true;
    }
}


void graphViewer::mouseMoveEvent(QMouseEvent* event)
{
   if (event->buttons() == Qt::LeftButton)
   {
       QPoint ab = mapToScene(event->pos()).toPoint();
       if(rubberband)
           rubberband->resize(ab);
   }
   else
   {
       Vcell *voronoi_cell = reinterpret_cast<Vcell*>(itemAt(event->pos()));
       if (voronoi_diagram.contains(voronoi_cell))
       {
           QString hl_text = QString("Lipid: %1\nArea: %2\nThickness: %3").arg(voronoi_cell->a->getResname()).arg(voronoi_cell->a->getArea()).arg(voronoi_cell->a->getThick());
           hover_label->setText(hl_text);
           hover_label->move(event->x() + 20, event->y());
           hover_label->show();
       }
       else
           hover_label->hide();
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
        scene()->removeItem(rubberband);
        delete rubberband;
        rubberband = nullptr;
        scene()->blockSignals(false);
        emit rubbingended();
    }
    QGraphicsView::mouseReleaseEvent(event);
}


void graphViewer::wheelEvent(QWheelEvent *event)
{
    if(event->angleDelta().y() > 0) // Zoom in
        scale_factor = scale_factor * 1.1;
    else
        scale_factor = scale_factor / 1.1;

    setTransform(QTransform(scale_factor, 0, 0, -scale_factor, 0, 0));
    ml->setScale(1 / scale_factor);
    int width = viewport()->width();
    QPointF p = this->mapToScene(width - 200, 10);
    ml->setPos(p);
    updateGrid();
//    set_zoom();
    qDebug() << sceneRect() << "\n";
    qDebug() << transformationAnchor() << "\n";
    qDebug() << horizontalScrollBar()->value() << "  " << verticalScrollBar()->value() << "\n";
}


void graphViewer::resizeEvent(QResizeEvent* event)
{
    QSize viewport_size = event->size();
    int vp_width = viewport_size.width();
    int vp_height = viewport_size.height();
    QRectF expanded_scene_rect(mapToScene(-vp_width, -vp_height), mapToScene(rect().bottomRight() + QPoint(vp_width, vp_height)));
    setSceneRect(expanded_scene_rect);
    int width = viewport()->width();
    QPointF p = this->mapToScene(width - 200, 10);
    ml->setPos(p);
}


void graphViewer::set_zoom()
{
    setTransform(QTransform(scale_factor, 0, 0, -scale_factor, 0, 0));
    ml->setScale(1 / scale_factor);
    int width = viewport()->width();
    QPointF p = this->mapToScene(width - 200, 10);
    ml->setPos(p);
    updateGrid();
}


//void graphViewer::SetCenter(const QPointF& centerPoint)
//{
//    QRectF visibleArea = mapToScene(rect()).boundingRect();
//    QRectF sceneBounds = sceneRect();

//    double boundX = visibleArea.width() / 2.0;
//    double boundY = visibleArea.height() / 2.0;
//    double boundWidth = sceneBounds.width() - 2.0 * boundX;
//    double boundHeight = sceneBounds.height() - 2.0 * boundY;

//    QRectF bounds(boundX, boundY, boundWidth, boundHeight);

//    if(bounds.contains(centerPoint))
//        CurrentCenterPoint = centerPoint;
//    else
//    {
//        if(visibleArea.contains(sceneBounds))
//            CurrentCenterPoint = sceneBounds.center();
//        else
//        {
//            CurrentCenterPoint = centerPoint;
//            if(centerPoint.x() > bounds.x() + bounds.width())
//                CurrentCenterPoint.setX(bounds.x() + bounds.width());
//            else if(centerPoint.x() < bounds.x())
//                CurrentCenterPoint.setX(bounds.x());

//            if(centerPoint.y() > bounds.y() + bounds.height())
//                CurrentCenterPoint.setY(bounds.y() + bounds.height());
//            else if(centerPoint.y() < bounds.y())
//                CurrentCenterPoint.setY(bounds.y());
//        }
//    }
//    centerOn(CurrentCenterPoint);
//}


//QPointF graphViewer::GetCenter()
//{
//    return CurrentCenterPoint;
//}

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
            const int gridSize = int(gridspace * 10 * scale_factor);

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
            for (qreal y = top; y > rect.bottom(); y -= gridSize)
            {
                QGraphicsLineItem *line = new QGraphicsLineItem(
                            QLineF(rect.left(), y, rect.right(), y));
                line->setPen(grid_pen);
                scene()->addItem(line);
                lines.push_back(line);
                i++;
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

    lines.clear();
    return true;
}


void graphViewer::set_margins(double min_area, double max_area, double min_thickness, double max_thickness)
{
    this->minarea = max(0.0, min_area);
    this->maxarea = max(0.0, max_area);
    this->minthick = max(0.0, min_thickness);
    this->maxthick = max(0.0, max_thickness);
}


void graphViewer::update_info(QString name, double time, int frame, double avg_apl, double avg_thickness)
{
    QString voro_info = QString("%1\nTime: %2 ns\nFrame: %3\nAverage APL: %4\nAverage Thickness: %5").arg(name).arg(time / 1000).arg(frame).arg(avg_apl).arg(avg_thickness);
    ml->setText(voro_info);
}


void graphViewer::meta_labels()
{
    // reflect horizontally
    QTransform reflect_transform(1, 0, 0, -1, 0, 0);
    ml->setTransform(reflect_transform);

    int width = viewport()->width();
    QPointF p = this->mapToScene(width - 200, 10);
    ml->setPos(p);
    this->scene()->addItem(ml);
}
