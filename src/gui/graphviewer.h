#ifndef GRAPHVIEWER_H
#define GRAPHVIEWER_H
#include <QtWidgets>
#ifdef QT_DEBUG
#include <QDebug>
#endif
#include <algorithm>

#include "coredata/core.h"
#include "coredata/atom.h"
#include "coredata/membran.h"
#include "gui/graphicobjects/vcell.h"
#include "gui/CustomRubberBand.h"
#include "gui/datamodels/treecellmodell.h"
#include "gui/graphicobjects/legend.h"
#include "colorgradients.hpp"

using namespace std;

class graphViewer : public QGraphicsView
{
    Q_OBJECT

public:
    graphViewer(core *simulation, QWidget *parent = nullptr);
    void show_legend(int method);
    void toggleAntialiasing(bool checked);
    void toggleBeats(bool a);
    QHash <int, Layer*> scenes;
    TreeCellModell *treeCell;
    int actualframenum;
    int gridsel;
    int gridspace;
    bool rubbing;
    double xmin,xmax;
    bool legendselect;
    void showgrid();
    void set_margins(double min_area, double max_area, double min_thickness, double max_thickness);
    void updatelegend(int method);
    QColor linecolor, bgcolor, selectcolor, gridcolor;
    QList<int> numbers;
    QList <QColor> colorlist;
    void setselect(int number);
    void setunselect(int number);
    void clearScene();
    bool clear();
    void updateGrid();
    double max_area(){return globalmaxarea;}
    double min_area(){return globalminarea;}
    void update_info(QString name, double time, int frame, double avg_apl, double avg_thickness);
    void meta_labels();
    void set_zoom();
    QList<Vcell*> voronoi_diagram;
    int frame;

private:
    QLabel *scale_markings;
    double scale_factor;
    QLabel *max_legend_value, *min_legend_value;
    QWidget *legend;
    QLabel *hover_label;
    double minarea,
           minthick,
           maxarea,
           maxthick,
           globalminarea,
           globalminthick,
           globalmaxarea,
           globalmaxthick;
    QGraphicsSimpleTextItem *ml;
    core *simulation;
    bool drag;
    void autocomputeSceneSize(const QList<QRectF>& region);

protected:
    QPointF CurrentCenterPoint;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
//    void SetCenter(const QPointF& centerPoint);
    QGraphicsScene *thescene;
//    QPointF GetCenter();
    QPoint startPoint;
    CustomRubberBand *rubberband;
    QVector<QGraphicsLineItem*> lines;
    int framenum;
    double actualthick, actualarea;

signals:
    void rubbingended();
};
#endif
