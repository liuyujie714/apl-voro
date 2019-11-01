#include "plotwindow3d.h"
//#include "surfacefunktion.h"


Plotwindow3D::Plotwindow3D(QWidget *parent):
    QMainWindow(parent)
{


    QToolBar *toolBar = new QToolBar(this);
    resslider = new QSlider(this);
    resslider->setRange(1,10);
    resslider->setOrientation(Qt::Horizontal);

    actualframe = 0;

    sidechooser = new QComboBox(this);
    sidechooser->addItem("Upside");
    sidechooser->addItem("Downside");
    spin = new QDoubleSpinBox(this);
    spin->setMinimum(0.1);
    spin->setMaximum(50.0);
    spin->setValue(1.0);
    spin->setSingleStep(0.1);

    mtype = new QComboBox(this);
    mtype->addItem("Area per Lipid");
    mtype->addItem("Thickness");

  //  ptype = new QComboBox(this);
  //  ptype->addItem("Triangles");
  //  ptype->addItem("Interpolated");


    btnPlot = new QToolButton(toolBar);
    btnPlot->setObjectName(QString::fromUtf8("ExportPlot"));
    btnPlot->setIcon(QIcon(QPixmap(":img/graphexport.png")));
    btnPlot->setText("Export");
    btnPlot->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    toolBar->addWidget(btnPlot);

    toolBar->addWidget(btnPlot);
    connect(btnPlot, SIGNAL(clicked()), SLOT(exportPlot()));

    btnExport = new QToolButton(toolBar);
    btnExport->setObjectName(QString::fromUtf8("Image"));
    btnExport->setIcon(QIcon(QPixmap(":img/imagexport.png")));
    btnExport->setText("Image");
    btnExport->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

    toolBar->addWidget(btnExport);
    connect(btnExport, SIGNAL(clicked()), SLOT(exportDocument()));


    toolBar->addWidget(sidechooser);
    toolBar->addWidget(mtype);
 //   toolBar->addWidget(ptype);
    toolBar->addWidget(spin);




    connect(sidechooser,SIGNAL(currentIndexChanged(int)),this,SLOT(redrawstuff()));
    connect(mtype,SIGNAL(currentIndexChanged(int)),this,SLOT(redrawstuff()));
    connect(spin,SIGNAL(valueChanged(double)),this,SLOT(zScale()));
  //  connect(ptype,SIGNAL(currentIndexChanged(int)),this,SLOT(redrawstuff()));
    addToolBar(toolBar);




    plot = new Qwt3D::SurfacePlot(this);
    connect(resslider,SIGNAL(valueChanged(int)),plot,SLOT(setResolution(int)));


    //sf = new SurfaceFunktion(*plot);



   plot->setRotation(30,0,0);
   plot->setScale(1,1,1);
   plot->setShift(0,0,0);
   plot->setZoom(0.9);
  //int ff =  plot->coordinates()->axes.size();
  //int yy = ff;

  for (unsigned i=0; i!=plot->coordinates()->axes.size(); ++i)
   {
     plot->coordinates()->axes[i].setMajors(10);
     plot->coordinates()->axes[i].setMinors(4);
     plot->coordinates()->axes[i].setLabelColor(Qwt3D::RGBA(0,0,0.4));
   }



    plot->coordinates()->axes[Qwt3D::Z1].setAutoScale(true);
   plot->coordinates()->axes[Qwt3D::Z2].setAutoScale(true);
  plot->coordinates()->axes[Qwt3D::Z3].setAutoScale(true);
   plot->coordinates()->axes[Qwt3D::Z4].setAutoScale(true);


      plot->setCoordinateStyle(Qwt3D::BOX);
    //  plot->setPlotStyle(Qwt3D::WIREFRAME);
      plot->showColorLegend(true);
      plot->legend()->setLimits(0.0,10.0);

      QWidget *mw = new QWidget(this);
      QVBoxLayout *mvlayout = new QVBoxLayout;
      mvlayout->addWidget(plot);
      mvlayout->addWidget(resslider);
      mw->setLayout(mvlayout);

      setCentralWidget(mw);
}


void Plotwindow3D::redrawstuff()
{
    settheFunction();
     plot->setScale(1,1,spin->value());
}
void Plotwindow3D::zScale()
{
   settheFunction();
   plot->setScale(1,1,spin->value());
}


void Plotwindow3D::settheFunction()
{


    unsigned int columns =  mycore->framemembrans[actualframe].maxX;;
    unsigned int rows = mycore->framemembrans[actualframe].maxY;
    double minz = 0;
    double maxz =0;
    if(sidechooser->currentIndex()==0)
    {
       layer = mycore->framemembrans[actualframe].leaflets["upside"];
      QList<int> numbersX = mycore->framemembrans[actualframe].leaflets["upside"]->QHside.keys();
      for (int i = 0 ; i < numbersX.size(); i++ )
      {

              numbers.push_back(numbersX[i]);
      }
    }else
         {
          layer = mycore->framemembrans[actualframe].leaflets["downside"];
         QList<int> numbersX = mycore->framemembrans[actualframe].leaflets["downside"]->QHside.keys();
          for (int i = 0 ; i < numbersX.size(); i++ )
          {

                  numbers.push_back(numbersX[i]);
          }
         }

    if(mtype->currentIndex()==0)
      {

         minz =layer->Minarea;
         maxz =layer->Maxarea;

       }else
           {
            minz =layer->Minthick;
            maxz =layer->Maxthick;

           }


        {

            plot->setResolution(resslider->value());

            plotInterpolated(columns, rows);
        }






    plot->legend()->setLimits(minz,maxz);

    plot->showColorLegend(true);
   // plot->legend()->setLimits(0,10);

    plot->coordinates()->axes[Qwt3D::X1].setLabelString(QString("X-Axis"));
    plot->coordinates()->axes[Qwt3D::Y1].setLabelString("Y-Axis");
    plot->coordinates()->axes[Qwt3D::Y2].setLabelString("Y-Axis");
   // plot->coordinates()->axes[Qwt3D::Z1].setLabelString("Z-Axis");
       plot->updateData();
       plot->updateGL();



}



void Plotwindow3D::plotInterpolated(int columns, int rows)
{
    if(mtype->currentIndex()==0)
        plot->loadFromData(layer->Areaplot,columns,rows,layer->minimumx/10.0,layer->maximumx/10.0,layer->minimumy/10.0,layer->maximumy/10.0);
    if(mtype->currentIndex()==1)
        plot->loadFromData(layer->thickplot,columns,rows,layer->minimumx/10.0,layer->maximumx/10.0,layer->minimumy/10.0,layer->maximumy/10.0);

}







void Plotwindow3D::exportDocument()
{
    QString fileName = QDir::homePath();
    fileName += "/";
     fileName += "graph";




    const QList<QByteArray> imageFormats =
        QImageWriter::supportedImageFormats();

    QStringList filter;



    if ( imageFormats.size() > 0 )
    {

        for ( int i = 0; i < imageFormats.size(); i++ )
        {

            QString imageFilter;
            if ( i > 0 )
            imageFilter += " ";
            imageFilter += "*.";
            imageFilter += imageFormats[i];
            QString up;// = "\"";
            up += imageFormats[i].toUpper();
            up += "(";
            imageFilter += ")";
            up += imageFilter;
            filter += up;

        }

    }

    fileName = QFileDialog::getSaveFileName(
        this, "Export File Name", fileName,
        filter.join(";;"), NULL, QFileDialog::DontConfirmOverwrite);


    if ( !fileName.isEmpty() )
    {
        QFileInfo fi(fileName);
        QString ext = fi.suffix();
        Qwt3D::IO::save(plot, fileName, ext);
    }


}



bool Plotwindow3D::exportPlot()
{
    unsigned int columns =  mycore->framemembrans[actualframe].maxX;;
    unsigned int rows = mycore->framemembrans[actualframe].maxY;

         QString fp = QDir::homePath();
         fp += "/graph.dat";

      QString fileName = QFileDialog::getSaveFileName(this, tr("Save File"),
                                                      fp,
                                                      tr("GnuPlot files (*.dat)"));
          if ( !fileName.isEmpty())
          {
              QDir::setCurrent(fileName);
              QFile file(fileName);
                   if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
                       return false;

                   QTextStream out(&file);
                   out<<"# this data was written with VLayers"<<"\n";
                   out<<"# example commands for visualizing with gnuplot:"<<"\n";
                   out<<"# >plot set style data lines"<<"\n";
                   out<<"# >plot set contour base"<<"\n";
                   out<<"# >plot set surface"<<"\n";
                   out<<"# >plot set dgrid3d 60,50,1"<<"\n";
                   out<<"# >plot show contour"<<"\n";
                   out<<"# >plot set surface"<<"\n";
                   out<<"# >plot set pm3d"<<"\n";
                   out<<"# X"<<"   "<<"Y"<<"   "<<"Z"<<"\n";


                  for (unsigned int x = 0; x < rows; x++)
                  {

                    for (unsigned int y = 0; y < columns; y++)
                    {
                        if(mtype->currentIndex()==0)//Area
                              out<<x<<"   "<<y<<"   "<<layer->Areaplot[x][y]<<"\n";
                        if(mtype->currentIndex()==1)//thick
                              out<<x<<"   "<<y<<"   "<<layer->thickplot[x][y]<<"\n";
                    }
                  }






}
          return true;
}


void Plotwindow3D::closeEvent(QCloseEvent *event)
{
emit plot3dclosed();
      event->accept();
}
