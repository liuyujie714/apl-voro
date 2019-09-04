#include "gui/plot2d/plot2dwindow.h"




class Zoomer: public QwtPlotZoomer
{
public:
    Zoomer(int xAxis, int yAxis, QwtPlotCanvas *canvas):
        QwtPlotZoomer(xAxis, yAxis, canvas)
    {
        setTrackerMode(QwtPicker::AlwaysOff);
        setRubberBand(QwtPicker::NoRubberBand);

        // RightButton: zoom out by 1
        // Ctrl+RightButton: zoom out to full size

        setMousePattern(QwtEventPattern::MouseSelect2,
            Qt::RightButton, Qt::ControlModifier);
        setMousePattern(QwtEventPattern::MouseSelect3,
            Qt::RightButton);
    }
};



Plot2DWindow::Plot2DWindow(QWidget *parent):
    QDockWidget(parent)
{


    setContextMenuPolicy(Qt::NoContextMenu);
    residues = new tree2dgraphs(this);
    currentDir = QDir::homePath();

    residues->setSelectionMode(QAbstractItemView::SingleSelection);
    connect(residues,SIGNAL(itemChanged(QTreeWidgetItem*,int)),this,SLOT(SelectedGraph(QTreeWidgetItem*)));
    connect(residues,SIGNAL(itemDoubleClicked(QTreeWidgetItem*,int)),this,SLOT(requestColor(QTreeWidgetItem*)));

    QStringList headerlist;
    headerlist.append("Name");
    headerlist.append("Plot");

    residues->setHeaderLabels(headerlist);
    residues->resizeColumnToContents(1);
    topareaitem = new QTreeWidgetItem;
    topareaitem->setText(0, "Area");
    topareaitem->setBackground(0,Qt::white);
    residues->addTopLevelItem(topareaitem);


    topthickitem = new QTreeWidgetItem;
    topthickitem->setText(0, "Thickness");
    topthickitem->setBackground(0,Qt::white);
    residues->addTopLevelItem(topthickitem);




     topSumItem = new QTreeWidgetItem;
     topSumItem->setText(0, "SumArea");
     topSumItem->setBackground(0,Qt::white);
     residues->addTopLevelItem(topSumItem);

    d_plot = new Plot2D(this);

    const int margin = 5;
    d_plot->setContentsMargins(margin, margin, margin, 0 );

    setContextMenuPolicy(Qt::NoContextMenu);

    d_zoomer[0] = new Zoomer(QwtPlot::xBottom, QwtPlot::yLeft, (QwtPlotCanvas*)d_plot->canvas());
    d_zoomer[0]->setRubberBand(QwtPicker::RectRubberBand);
    d_zoomer[0]->setRubberBandPen(QColor(Qt::green));
    d_zoomer[0]->setTrackerMode(QwtPicker::ActiveOnly);
    d_zoomer[0]->setTrackerPen(QColor(Qt::black));

    d_zoomer[1] = new Zoomer(QwtPlot::xBottom, QwtPlot::yRight, (QwtPlotCanvas*)d_plot->canvas());


    d_panner = new QwtPlotPanner(d_plot->canvas());
    d_panner->setMouseButton(Qt::MidButton);

    d_picker = new QwtPlotPicker(QwtPlot::xBottom, QwtPlot::yLeft,
        QwtPlotPicker::CrossRubberBand, QwtPicker::AlwaysOn,
        d_plot->canvas());
    d_picker->setStateMachine(new QwtPickerDragPointMachine());
    d_picker->setRubberBandPen(QColor(Qt::green));
    d_picker->setRubberBand(QwtPicker::CrossRubberBand);
    d_picker->setTrackerPen(QColor(Qt::black));


    toolBar = new QToolBar(this);
    toolBar->setFloatable(false);

    btnZoom = new QToolButton(toolBar);
    btnZoom->setObjectName(QString::fromUtf8("Zoom"));
    btnZoom->setIcon(QIcon(QPixmap(":img/lupe.png")));
    btnZoom->setCheckable(true);
    btnZoom->setText("Zoom");
    btnZoom->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    toolBar->addWidget(btnZoom);
    connect(btnZoom, SIGNAL(toggled(bool)), SLOT(enableZoomMode(bool)));

    btnResetZoom = new QToolButton(toolBar);
    btnResetZoom->setObjectName(QString::fromUtf8("Reet"));
    btnResetZoom->setIcon(QIcon(QPixmap(":img/lupecross.png")));

    btnResetZoom->setText("Reset zoom");
    btnResetZoom->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    toolBar->addWidget(btnResetZoom);
    connect(btnResetZoom, SIGNAL(clicked()), SLOT(resetZoom()));


    btnBgCOLOR = new QToolButton(toolBar);
    btnBgCOLOR->setObjectName(QString::fromUtf8("Color"));
    btnBgCOLOR->setIcon(QIcon(QPixmap(":img/ColorOption.png")));
    btnBgCOLOR->setText("Coloring");
    btnBgCOLOR->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    toolBar->addWidget(btnBgCOLOR);
    connect(btnBgCOLOR, SIGNAL(clicked()),this, SLOT(setBGColor()));

    marker = new QToolButton(toolBar);
    marker->setObjectName(QString::fromUtf8("Marker"));
    marker->setIcon(QIcon(QPixmap(":img/Marke.png")));
    marker->setCheckable(true);
    marker->setText("Marker");
    marker->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    toolBar->addWidget(marker);
    connect(marker, SIGNAL(toggled(bool)),this, SLOT(displayMarker(bool)));


    graphexp = new QToolButton(toolBar);
    graphexp->setObjectName(QString::fromUtf8("graphexp"));
    graphexp->setIcon(QIcon(QPixmap(":img/graphexport.png")));
    graphexp->setText("Export");
    graphexp->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    toolBar->addWidget(graphexp);
    connect(graphexp,SIGNAL(clicked()),this,SLOT(exportGraphs()));



    addGraph = new QPushButton(this);

    addGraph->setObjectName(QString::fromUtf8("AddGraph"));
    addGraph->setIcon(QIcon(QPixmap(":img/Button-Add-icon.png")));
    addGraph->setIconSize(QSize(30,30));
    addGraph->setFixedSize(32,32);
    addGraph->setStyleSheet("QPushButton { border: none }");



    remGraph = new QPushButton(this);
    remGraph->setObjectName(QString::fromUtf8("RemoveGraph"));
    remGraph->setIcon(QIcon(QPixmap(":img/minus.png")));
    remGraph->setIconSize(QSize(30,30));
    remGraph->setFixedSize(32,32);
    remGraph->setStyleSheet("QPushButton { border: none }");


    connect(remGraph,SIGNAL(clicked()),this,SLOT(remSelectedGraph()));

    leftside = new QWidget(this);
    QHBoxLayout *Buttons = new QHBoxLayout;
    Buttons->addWidget(addGraph);
    Buttons->addWidget(remGraph);

    QVBoxLayout *treeButtons = new QVBoxLayout;
    treeButtons->addWidget(residues);
    treeButtons->addLayout(Buttons);
    leftside->setLayout(treeButtons);
    leftside->setMaximumWidth(180);

    QSplitter *sp = new QSplitter(this);
    sp->addWidget(leftside);
    sp->addWidget(d_plot);

    QMainWindow *main_window = new QMainWindow(parent);
    main_window->setCentralWidget(sp);


    btnExport = new QToolButton(toolBar);
    btnExport->setObjectName(QString::fromUtf8("Export"));
    btnExport->setIcon(QIcon(QPixmap(":img/imagexport.png")));
    btnExport->setText("Image");
    btnExport->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    toolBar->addWidget(btnExport);
    connect(btnExport, SIGNAL(clicked()), SLOT(exportDocument()));

    main_window->addToolBar(toolBar);
    setWidget(main_window);
    enableZoomMode(false);
}


bool Plot2DWindow::exportGraphs()
{
   QList<QTreeWidgetItem*>selected =  residues->selectedItems();
   //QTreeWidgetItem *item = selected[0];
     if(selected.size() == 0)
     {
         QMessageBox msgBox;
         msgBox.setText("No selected Graph....");
         msgBox.exec();
     }
     else if(selected[0]->parent() == 0)
     {
         QMessageBox msgBox;
         msgBox.setText("No selected Graph....");
         msgBox.exec();
     }
     else
     {
       QwtPlotCurve *mc;
       QTreeWidgetItem *item = selected[0];
       if(item->parent()->text(0) == "Area" && d_curvesArea->find(item->text(0))!= d_curvesArea->end())
          {
          mc = d_curvesArea->find(item->text(0)).value().first;
          }
       if(item->parent()->text(0) == "Thickness" && d_curvesThick->find(item->text(0))!=d_curvesThick->end())
          {
           mc =  d_curvesThick->find(item->text(0)).value().first;
           }
       if(item->parent()->text(0) == "SumArea" && d_curvesSumArea->find(item->text(0))!=d_curvesSumArea->end())
          {
          mc = d_curvesSumArea->find(item->text(0)).value().first;
          }
       QString fp = currentDir;
       fp += "/graph.xvg";
     //  fp += "graph.xvg";


       QString fileName = QFileDialog::getSaveFileName(this, tr("Save File"),
                                  fp,
                                  tr("Grace plots (*.xvg)"));

                if ( !fileName.isEmpty())
                {

                    QDir *dir = new QDir(currentDir);
                    currentDir = dir->absoluteFilePath(fileName);




                        QFile file(fileName);
                             if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
                                 return false;

                             QTextStream out(&file);
                             out << "@type xy " <<"\n";



                       for (unsigned int j = 0; j <mc->data()->size(); j++)
                       {
                           out << mc->sample(j).x()<<"   "<< mc->sample(j).y()<<"\n";
                       }

                       file.close();
                    }


     }


return true;
}




void Plot2DWindow::exportDocument()
{
    QString fileName = currentDir;





    const QList<QByteArray> imageFormats =
        QImageWriter::supportedImageFormats();

    QStringList filter;
    filter += "PDF Documents (*.pdf)";

    if ( imageFormats.size() > 0 )
    {
        QString imageFilter("Images (");
        for ( int i = 0; i < imageFormats.size(); i++ )
        {
            if ( i > 0 )
                imageFilter += " ";
            imageFilter += "*.";
            imageFilter += imageFormats[i];
        }
        imageFilter += ")";

        filter += imageFilter;
    }

    fileName = QFileDialog::getSaveFileName(
        this, tr("Export File Name"), fileName,
        filter.join(";;"));



    if ( !fileName.isEmpty() )
    {
       QDir *dir = new QDir(currentDir);
       currentDir = dir->absoluteFilePath(fileName);
        QwtPlotRenderer renderer;

        // flags to make the document look like the widget
        renderer.setDiscardFlag(QwtPlotRenderer::DiscardBackground, false);
        //renderer.setLayoutFlag(QwtPlotRenderer::KeepFrames, true);

        renderer.renderDocument(d_plot, fileName, QSizeF(300, 200), 85);
    }
}

void Plot2DWindow::resetZoom()
{
    d_plot->setAxisScale(QwtPlot::xBottom ,minxBottom, maxXBottom);


     d_plot->setAxisScale(QwtPlot::yLeft ,minyleft, maxyleft);

     d_plot->setAxisScale(QwtPlot::yRight ,minyright, maxyright);
      d_plot->setAxisAutoScale(QwtPlot::yLeft,true);
       d_plot->setAxisAutoScale(QwtPlot::yRight,true);
       d_plot->setAxisAutoScale(QwtPlot::xBottom,true);



    d_plot->replot();
    d_zoomer[0]->setZoomBase();
    d_zoomer[1]->setZoomBase();
}

void Plot2DWindow::enableZoomMode(bool on)
{

    // get axis min and max values to calculate a rectangle for initialize the zoomer
double xLowerBound,xUpperBound,yLowerBound,yUpperBound;


         xLowerBound = d_plot->axisScaleDiv(QwtPlot::xBottom).lowerBound();
         xUpperBound = d_plot->axisScaleDiv(QwtPlot::xBottom).upperBound();
         yLowerBound = d_plot->axisScaleDiv(QwtPlot::yLeft).lowerBound();
          yUpperBound = d_plot->axisScaleDiv(QwtPlot::yLeft).upperBound();


          // initialize the zoomer with auto scale values
          d_zoomer[0]->setZoomBase(QRectF(xLowerBound, yUpperBound, yUpperBound-yLowerBound, xUpperBound-xLowerBound) );

          d_zoomer[0]->setZoomBase(false);

    d_panner->setEnabled(on);

    d_zoomer[0]->setEnabled(on);
    d_zoomer[0]->zoom(0);
double xLowerBound1,xUpperBound1,yLowerBound1,yUpperBound1;


         xLowerBound1 = d_plot->axisScaleDiv(QwtPlot::xBottom).lowerBound();
         xUpperBound1 = d_plot->axisScaleDiv(QwtPlot::xBottom).upperBound();
         yLowerBound1 = d_plot->axisScaleDiv(QwtPlot::yLeft).lowerBound();
          yUpperBound1 = d_plot->axisScaleDiv(QwtPlot::yLeft).upperBound();

    // initialize the zoomer with auto scale values
    d_zoomer[1]->setZoomBase(QRectF(xLowerBound1, yUpperBound1, yUpperBound1-yLowerBound1, xUpperBound1-xLowerBound1) );
    // reset zoom level to 0
   d_zoomer[1]->setZoomBase(false);
   // d_zoomer[1]->setAxis(d_plot->xTop, d_plot->yRight);
    d_zoomer[1]->setEnabled(on);
       d_zoomer[1]->zoom(0);

    d_picker->setEnabled(!on);

}


void Plot2DWindow::setPlots()
{




    //toplist.clear();

      QList<QString> toparechildren;
      QList<QString> topthickchildren;
      QList<QString> topNBchildren;
      QList<QString> topSumchildren;
      for(int i = 0 ;i < topareaitem->childCount(); i++)
      {
          toparechildren.push_back(topareaitem->child(i)->text(0));
      }
      for(int i = 0 ;i < topthickitem->childCount(); i++)
      {
          topthickchildren.push_back(topthickitem->child(i)->text(0));
      }


      for(int i = 0 ;i < topSumItem->childCount(); i++)
      {
          topSumchildren.push_back(topSumItem->child(i)->text(0));
      }



     QHash<QString, QPair <QwtPlotCurve*, QTreeWidgetItem*> >::Iterator it;
    for(it = d_curvesArea->begin(); it != d_curvesArea->end(); it++)
     {

        if(!toparechildren.contains(it.value().second->text(0)))
           topareaitem->addChild(it.value().second);
     }

     for(it = d_curvesThick->begin(); it != d_curvesThick->end(); it++)
     {

if(!topthickchildren.contains(it.value().second->text(0)))
     topthickitem->addChild(it.value().second);
     }

     for(it = d_curvesSumArea->begin(); it != d_curvesSumArea->end(); it++)
     {

if(!topSumchildren.contains(it.value().second->text(0)))
     topSumItem->addChild(it.value().second);
     }

residues->resizeColumnToContents(1);
}





void Plot2DWindow::SelectedGraph(QTreeWidgetItem *item)
{
    if(item->parent())
    {

       if(item->parent()->text(0) == "Area" && d_curvesArea->find(item->text(0))!= d_curvesArea->end())
       {
           if(d_curvesArea->find(item->text(0)).value().second->checkState(1)==Qt::Checked)
              d_curvesArea->find(item->text(0)).value().first->attach(d_plot);

           else
               d_curvesArea->find(item->text(0)).value().first->detach();
       }
       if(item->parent()->text(0) == "Thickness" && d_curvesThick->find(item->text(0))!=d_curvesThick->end())
               {
           if(d_curvesThick->find(item->text(0)).value().second->checkState(1)==Qt::Checked)
              d_curvesThick->find(item->text(0)).value().first->attach(d_plot);
           else
               d_curvesThick->find(item->text(0)).value().first->detach();
               }

       if(item->parent()->text(0) == "SumArea" && d_curvesSumArea->find(item->text(0))!=d_curvesSumArea->end())
               {
           if(d_curvesSumArea->find(item->text(0)).value().second->checkState(1)==Qt::Checked)
             d_curvesSumArea->find(item->text(0)).value().first->attach(d_plot);
           else
              d_curvesSumArea->find(item->text(0)).value().first->detach();
               }


}
   d_plot->replot();
}



void Plot2DWindow::setAxis(double maxX, double miny1, double maxy1, double miny2, double maxy2)
{
    d_plot->enableAxis(QwtPlot::xTop,false);

        minxBottom = 0;
       maxXBottom = maxX;



       minyleft = miny1;
       maxyleft = maxy1;

       minyright = miny2;
       maxyright = maxy2;

    QString x_label("Time (Frames)");
    QString y_labelleft("Area ( ");
    y_labelleft += "nm";
   // y_labelleft += QChar(0x212B);
    y_labelleft +=  QChar(178);
    y_labelleft += QString(" )");

    QString y_labelright("Thickness (nm)");
   d_plot->setAxisTitle(QwtPlot::xBottom, x_label);
    d_plot->setAxisTitle(QwtPlot::yLeft, y_labelleft);
    d_plot->setAxisTitle(QwtPlot::yRight, y_labelright);
    d_plot->setAxisScale(QwtPlot::xBottom ,0, maxX);
  // d_plot->setAxisScale(QwtPlot::xTop ,0, maxX);
    d_plot->setAxisScale(QwtPlot::yLeft ,miny1, maxy1);
   d_plot->setAxisScale(QwtPlot::yRight ,miny2, maxy2);


   d_plot->setAxisAutoScale(QwtPlot::yLeft,true);
   d_plot->setAxisAutoScale(QwtPlot::yRight,true);
   d_plot->setAxisAutoScale(QwtPlot::xBottom,true);
  // d_plot->setAxisAutoScale(QwtPlot::xTop,true);

   d_plot->replot();

   d_zoomer[0]->setZoomBase();
   d_zoomer[1]->setZoomBase();

}

void Plot2DWindow::requestColor(QTreeWidgetItem *item)
{   if(item->parent())
    {
    if(item->parent()->text(0) == "Area" && d_curvesArea->find(item->text(0))!= d_curvesArea->end())
            {
             QColor mycolor = Qt::white;
             mycolor = QColorDialog::getColor(Qt::white, this );
             d_curvesArea->find(item->text(0)).value().first->setPen(QPen(mycolor));
             item->setBackgroundColor(0,mycolor);
             //SelectedGraph();
            }
    if(item->parent()->text(0) == "Thickness" && d_curvesThick->find(item->text(0))!=d_curvesThick->end())
            {
             QColor mycolor = Qt::white;
             mycolor = QColorDialog::getColor(Qt::white, this );
             d_curvesThick->find(item->text(0)).value().first->setPen(QPen(mycolor));
             item->setBackgroundColor(0,mycolor);
            // SelectedGraph();
            }

    if(item->parent()->text(0) == "SumArea" && d_curvesSumArea->find(item->text(0))!=d_curvesSumArea->end())
            {
             QColor mycolor = Qt::white;
             mycolor = QColorDialog::getColor(Qt::white, this );
             d_curvesSumArea->find(item->text(0)).value().first->setPen(QPen(mycolor));
             item->setBackgroundColor(0,mycolor);
             //SelectedGraph();
            }
    d_plot->replot();
    }

}


void Plot2DWindow::setBGColor()
{
    //QColor bgcolor = d_plot->canvasBackground().color();
    //QColor mcolor= d_plot->canvasBackground().color();
    Coloring2D *dcol;


     dcol = new Coloring2D(d_plot->canvasBackground().color(),d_plot->grid->majorPen().color(),d_plot->d_marker->linePen().color(),d_plot,this);


    dcol->setWindowFlags(Qt::Window);
    dcol->show();
}

void Plot2DWindow::displayMarker(bool a)
{
   d_plot->d_marker->setVisible(a);
}

void Plot2DWindow::remSelectedGraph()
{
    QHash<QString, QPair <QwtPlotCurve*, QTreeWidgetItem*> >::Iterator it;
   for(it = d_curvesArea->begin(); it != d_curvesArea->end(); it++)
    {

    if(it.value().second->isSelected()==true)
    {

         it.value().first->detach();

          d_plot->replot();

         topareaitem->removeChild(it.value().second);

       //  d_curvesArea->remove(it.value().second->text(0));

    }


    }

    for(it = d_curvesThick->begin(); it != d_curvesThick->end(); it++)
    {

        it.value().first->detach();
         d_plot->replot();
        topthickitem->removeChild(it.value().second);
       // d_curvesThick->remove(it.value().second->text(0));
    }

    for(it = d_curvesSumArea->begin(); it != d_curvesSumArea->end(); it++)
    {
        it.value().first->detach();
         d_plot->replot();
        topSumItem->removeChild(it.value().second);
       // d_curvesSumArea->remove(it.value().second->text(0));
    }




}

