#include "gui/plot2d/plottingwidget2d.h"

PlottingWidget2d::PlottingWidget2d(QWidget *parent)
    :QMainWindow(parent)
{


    plotwindow1 = new Plot2DWindow(this);
    plotwindow2 = new Plot2DWindow(this);
    plotwindow3 = new Plot2DWindowCrit(this);

    plotwindow4 = new Plot2DWindowCrit(this);

    connect(plotwindow1->addGraph,SIGNAL(clicked()),this,SLOT(addUpsidePlot()));

    connect(plotwindow2->addGraph,SIGNAL(clicked()),this,SLOT(addDownsidePlot()));
    QMainWindow *ww = new QMainWindow(0);
    QDockWidget *dock = new QDockWidget(tr("Upside Features"), ww);
        dock->setAllowedAreas(Qt::TopDockWidgetArea);
        dock->setWidget(plotwindow1);
        dock->setFeatures(QDockWidget::DockWidgetMovable|QDockWidget::DockWidgetFloatable);
        addDockWidget(Qt::TopDockWidgetArea, dock);

    QDockWidget *dock1 = new QDockWidget(tr("Downside Features"), parent);
            dock1->setAllowedAreas(Qt::BottomDockWidgetArea);
            dock1->setWidget(plotwindow2);
            dock1->setFeatures(QDockWidget::DockWidgetMovable|QDockWidget::DockWidgetFloatable);
            addDockWidget(Qt::BottomDockWidgetArea, dock1);

     QDockWidget *dock2 = new QDockWidget(tr("Upside Count"), parent);
                    dock2->setAllowedAreas(Qt::TopDockWidgetArea);
                    dock2->setWidget(plotwindow3);
                    dock2->setFeatures(QDockWidget::DockWidgetMovable|QDockWidget::DockWidgetFloatable);
                    addDockWidget(Qt::TopDockWidgetArea, dock2);

     QDockWidget *dock3 = new QDockWidget(tr("Downside Count"), parent);
                        dock3->setAllowedAreas(Qt::BottomDockWidgetArea);
                        dock3->setWidget(plotwindow4);
                        dock3->setFeatures(QDockWidget::DockWidgetMovable|QDockWidget::DockWidgetFloatable);
                        addDockWidget(Qt::BottomDockWidgetArea, dock3);


            setTabPosition(Qt::BottomDockWidgetArea,QTabWidget::North);
            setTabPosition(Qt::TopDockWidgetArea,QTabWidget::North);
           // tabifyDockWidget(dock,dock1);

   // QSplitter *sp = new QSplitter(this);
    //sp->setOrientation(Qt::Vertical);
    //sp->addWidget(plotwindow1);
    //sp->addWidget(plotwindow2);
   // QWidget w;
    //setCentralWidget(w);
/*
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(sp);
    setLayout(layout);
    */


}

void PlottingWidget2d::addUpsidePlot()
{
    emit addnewPlot(0);
}

void PlottingWidget2d::addDownsidePlot()
{
    emit addnewPlot(1);
}



void PlottingWidget2d::setAxis(QList<QHash<QString, QPair <QwtPlotCurve*, QTreeWidgetItem*> >* > &plots)
{
    plotwindow1->d_curvesArea = plots[0];
     plotwindow1->d_curvesThick = plots[1];

      plotwindow1->d_curvesSumArea = plots[2];

      plotwindow2->d_curvesArea = plots[3];
       plotwindow2->d_curvesThick = plots[4];

        plotwindow2->d_curvesSumArea = plots[5];

        plotwindow1->setAxis(xvalue,minareaup,maxareaup,minthickup,maxthickup);
       plotwindow2->setAxis(xvalue,minareadown,maxareadown,minthickdown,maxthickdown);
      // plotwindow3->setAxis();
       // plotwindow4->setAxis();


}



void PlottingWidget2d::setMarker(double x)
{
    plotwindow1->d_plot->setMarkerPos(x);
    plotwindow2->d_plot->setMarkerPos(x);

}

void PlottingWidget2d::closeEvent(QCloseEvent *event)
{
emit plot2dclosed();
      event->accept();
}
