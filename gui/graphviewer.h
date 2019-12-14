#ifndef GRAPHVIEWER_H
#define GRAPHVIEWER_H
#include <QtWidgets>

#include "coredata/atom.h"
#include "coredata/membran.h"
#include "gui/graphicobjects/vcell.h"
#include "gui/CustomRubberBand.h"
#include "gui/datamodels/treecellmodell.h"
#include "gui/graphicobjects/legend.h"
#include "colorgradients.hpp"

class graphViewer : public QGraphicsView
{
    Q_OBJECT

public:
    graphViewer(QWidget *parent = nullptr);
    void show_legend(int method);
    void toggleAntialiasing(bool checked);
    void toggleBeats(bool a);
    QHash <int, Layer*> scenes;
    TreeCellModell *treeCell;
    int actualframenum;
    int gridsel;
    int gridspace;
    double minarea,
           minthick,
           maxarea,
           maxthick,
           globalminarea,
           globalminthick,
           globalmaxarea,
           globalmaxthick;
    int useglobalminthick, useglobalmaxthick, useglobalminarea, useglobalmaxarea;

    bool rubbing;
    double xmin,xmax;
    bool legendselect;
    void showgrid();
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

    void updatelegend(int method);

    QColor linecolor, bgcolor, selectcolor, gridcolor;

    QList<int> numbers;
    QList <QColor> colorlist;

    QList< QGraphicsRectItem *> thelegendlist;

    QList< QGraphicsTextItem *>labellist;

    void setselect(int number);
    void setunselect(int number);
    void clearScene();
    bool clear();
    void updateGrid();

private:
    QLabel *scale_markings;
    QLabel *max_legend_value, *min_legend_value;
    QWidget *legend;

protected:
    QPointF CurrentCenterPoint;
    void wheelEvent(QWheelEvent *event);
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent* event);
    void mouseReleaseEvent(QMouseEvent *event);
    void SetCenter(const QPointF& centerPoint);

    QGraphicsScene *thescene;
    QPointF GetCenter();

    QPoint startPoint;
    CustomRubberBand *rubberband;
    QVector<QGraphicsLineItem*> lines;
    int framenum;
    double actualthick, actualarea;
    void scaleView(qreal scaleFactor);

signals:
    void rubbingended();
};
#endif
