#ifndef PLOTTINGWIDGET2D_H
#define PLOTTINGWIDGET2D_H
#include <QDockWidget>
#include "gui/plot2d/plot2dwindow.h"
#include "gui/plot2d/plot2dwindowcrit.h"
#include "gui/plot2d/plottingmenuewindow.h"


class PlottingWidget2d: public QMainWindow
{
    Q_OBJECT

public:
    PlottingWidget2d(QWidget *parent);
    Plot2DWindow *plotwindow1,*plotwindow2;
    Plot2DWindowCrit *plotwindow3,*plotwindow4;
    QVector<int> Upsidenumbers, Downsidenumbers;
    double minareaup, maxareaup, minareadown, maxareadown, minthickup, maxthickup, minthickdown, maxthickdown;
    int xvalue;
    QStringList UpsideResidues, DownsideResidues;
    void setAxis( QList<QHash<QString, QPair <QwtPlotCurve*, QTreeWidgetItem*> >* > &plots);
    void setMarker(double x);

private slots:
    void addUpsidePlot();
    void  closeEvent(QCloseEvent *event);
    void addDownsidePlot();

signals:
    void addnewPlot(int side);
    void plot2dclosed();
};

#endif // PLOTTINGWIDGET2D_H
