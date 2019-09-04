//**************************************************************
//
//           Copyright (c) 2012 - 2013 by Gunther Lukat
//
//
//    This program is free software; you can redistribute it and/or modify
//    it under the terms of the GNU General Public License as published by
//    the Free Software Foundation; either version 2 of the License, or
//    (at your option) any later version.
//
//    This program is distributed in the hope that it will be useful,
//    but WITHOUT ANY WARRANTY; without even the implied warranty of
//    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//    GNU General Public License for more details.
//
//    You should have received a copy of the GNU General Public License
//    along with this program; if not, write to the Free Software
//    Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307
//    USA or visit their web site at www.gnu.org .
//**************************************************************

#include "gui/mainwindow.h"



MainWindow::MainWindow()
{
     setWindowTitle("APL@Voro Version 3.1.0");

     QRect available_geom = QDesktopWidget().availableGeometry();
     QRect current_geom = frameGeometry();
     setGeometry(available_geom.width() / 2 - current_geom.width() / 2,
                             available_geom.height() / 2 - current_geom.height() / 2,
                             current_geom.width(),
                             current_geom.height());

     doprecalculate =0;

     framenum = 0;
     next_memID = 0;

     menuBar = new QMenuBar(this);



     mytree = new QWidget(this);
     mytree->setWindowFlags(Qt::Window);
     mytree->setWindowTitle("Lipid Selection");
     moleculeTree =new Treeviewer(this);


     PropertiesTables = new PropertyWindow(this);

     tables = new Tableviewer(0, this);

     startProject = new Projectwindow(this);

     indextree = new Indextree(this);

     pw = new PlottingMenueWindow(this);

     pw->setWindowFlags(Qt::Window |  Qt::WindowStaysOnTopHint);

     plotwindow=new PlottingWidget2d(this);

     plotwindow->setWindowFlags(Qt::Window);

     plot3dwindow = new Plotwindow3D(this);

     plot3dwindow->setWindowFlags(Qt::Window);

     setupWidgets();

     run = new QPushButton;

     run->setText("RUN");

     run->setDisabled(true);

    openMembranesList = new QListWidget();



    controller= new controllerWidget(nullptr);
    bottomToolBar = new QToolBar();
    bottomToolBar->setMovable(false);
    bottomToolBar->addWidget(controller);
    this->addToolBar(Qt::BottomToolBarArea, bottomToolBar);

    leftToolBar = new QToolBar();
    leftToolBar->addWidget(openMembranesList);
    leftToolBar->setMovable(false);
    this->addToolBar(Qt::LeftToolBarArea, leftToolBar);

    setupMenue();

    setMenuBar(menuBar);

    treelayout = new QVBoxLayout;

    treelayout->addWidget(moleculeTree);

    treelayout->addWidget(run,1,Qt::AlignLeft);

    mytree->setLayout(treelayout);

    setupConnections();
}



/*
 *Setup the GUI
 *
 *
 */

void MainWindow::setupviews()
{

#ifndef QT_NO_OPENGL
    //view1->setViewport(new QGLWidget(QGLFormat(QGL::DirectRendering)));
    //view2->setViewport(new QGLWidget(QGLFormat(QGL::DirectRendering)));
#endif
    //
    //view1->setScene(scene1);
    //view2->setScene(scene2);
}

void MainWindow::setupMenue()
{
    openAct = new QAction(tr("&New"),this);
    openAct->setShortcuts(QKeySequence::New);
    openAct->setStatusTip(tr("Open a Coordinate File"));

    quit = new QAction(tr("&Quit"),this);
    quit->setShortcuts(QKeySequence::Close);

    read_selection = new QAction(tr("&Load selection index(.ndx)"),this);



    showtableAct = new QAction(tr("&Averages"),this);
    showtableAct->setCheckable(true);
    showtableAct->setDisabled(true);

    antialiasingAct = new QAction(tr("&Antialiasing"),this);
    antialiasingAct->setCheckable(true);



    propertiesAct = new QAction(tr("&Properties"),this);
    propertiesAct->setCheckable(true);
    propertiesAct->setEnabled(false);

    show2dPlot = new QAction(tr("&2D Plotting View"),this);
    show2dPlot->setEnabled(false);
    show2dPlot->setCheckable(true);

    show3dPlot = new QAction(tr("&3D Plotting View"),this);
    show3dPlot->setEnabled(false);
    show3dPlot->setCheckable(true);

    manualhelp = new QAction(tr("&Manual"),this);
    about = new QAction(tr("&About"),this);

    showDownside = new QAction(tr("&Downside Voronoi"),this);
    showDownside->setCheckable(true);



    filemenu = new QMenu("&File",menuBar);
    filemenu->addAction(openAct);
    filemenu->addAction(quit);
    filemenu->addAction(read_selection);
    read_selection->setEnabled(false);
    menuBar->addMenu(filemenu);



    optionmenu = new QMenu("&Options",menuBar);
    optionmenu->addAction(antialiasingAct);
    menuBar->addMenu(optionmenu);

    windowmenu = new QMenu("&Window",menuBar);
    windowmenu->addAction(showDownside);
    windowmenu->addAction(showtableAct);
    windowmenu->addAction(propertiesAct);
    menuBar->addMenu(windowmenu);

    plottingMenu = new QMenu("&Plot",menuBar);
    plottingMenu->addAction(show2dPlot);
    plottingMenu->addAction(show3dPlot);
    menuBar->addMenu(plottingMenu);

    helpmenu = new QMenu("&Help",menuBar);
    helpmenu->addAction(manualhelp);
    helpmenu->addAction(about);
    menuBar->addMenu(helpmenu);
}


void MainWindow::setupWidgets()
{

      mytree->setWindowFlags(Qt::Window);

      PropertiesTables->setWindowFlags(Qt::Window);

      PropertiesTables->setGeometry(120,120,300,500);

      tables->setWindowFlags(Qt::Window);

      tables->setWindowTitle("Averages");

      indextree->setWindowFlags(Qt::Window |Qt::WindowStaysOnTopHint);

      indextree->setWindowTitle("Choose Proteingroup..");

      startProject->setWindowFlags(Qt::Window);

      startProject->setWindowTitle("New Project");

      startProject->browseTrr->setDisabled(true);

      startProject->okay->setDisabled(true);
}


void MainWindow::setupConnections()
{
    connect(openAct,SIGNAL(triggered()),this,SLOT(setupProject()));

    connect(about,SIGNAL(triggered()),this,SLOT(aboutdialog()));

    connect(read_selection,SIGNAL(triggered()),this,SLOT(read_selection_file()));

    connect(quit,SIGNAL(triggered()),this,SLOT(close()));

    connect(startProject,SIGNAL(done(QString,QString,QString,int,int,double,double,double, int, int, int)),this,SLOT(projectcreated(QString,QString,QString,int,int,double,double,double, int, int, int)));

    connect(indextree,SIGNAL(done(int, double, double)),this,SLOT(setProteinoptions(int, double, double)));

    connect(antialiasingAct,SIGNAL(toggled(bool)),this,SLOT(toggleAntialiasing()));

    connect(showtableAct,SIGNAL(triggered()),this,SLOT(showtable()));

    connect(tables,SIGNAL(closing()),this,SLOT(tableclosed()));

    connect(propertiesAct,SIGNAL(toggled(bool)),this,SLOT(showProperties(bool)));

    connect(controller,SIGNAL(needredraw()),this,SLOT(setColoringMethod()));

    connect(moleculeTree->moleculeTree,SIGNAL(itemChanged(QTreeWidgetItem*,int)),this,SLOT(selectionMade()));

    connect(run,SIGNAL(clicked()),this,SLOT(getSites()));

    connect(PropertiesTables,SIGNAL(closing()),this,SLOT(propertiesclosed()));

    connect(show3dPlot,SIGNAL(toggled(bool)),this,SLOT(showPlot3dWindow(bool)));

    connect(manualhelp,SIGNAL(triggered()),this,SLOT(showManual()));

    connect(show2dPlot,SIGNAL(toggled(bool)),this,SLOT(show_2D_plottingWindow(bool)));

    connect(plotwindow,SIGNAL(addnewPlot(int)),this,SLOT(addPlot(int)));

    connect(pw,SIGNAL(getSelection(int)),this,SLOT(setPWSelection(int)));

    connect(pw,SIGNAL(plotcreated(int)),this,SLOT(update2dplottingwindow(int)));

    connect(showDownside,SIGNAL(toggled(bool)),this,SLOT(showDownVoro(bool)));

//    connect(Vview2,SIGNAL(closing()),this,SLOT(downvoroclosed()));

//    connect(Vview2,SIGNAL(critcreate(int)),this,SLOT(updatecrit(int)));

//    connect(Vview,SIGNAL(critcreate(int)),this,SLOT(updatecrit(int)));

    connect(plot3dwindow, SIGNAL(plot3dclosed()),this,SLOT(plot3dclosed()));
    connect(plotwindow, SIGNAL(plot2dclosed()),this,SLOT(plot2dclosed()));

    connect(PropertiesTables, SIGNAL(updateRequest()),this,SLOT(showSelectedFrameProps()));

}


/*SLOTS*/


/*Called by &New. Create a new project: */


void MainWindow::plot2dclosed()
{
    show2dPlot->setChecked(false);
    d_curvesAreaUPSIDE.clear();
    d_curvesThickUPSIDE.clear();
    d_curvesNBUPSIDE.clear();
    d_curvesSumAreaUPSIDE.clear();
    d_curvesAreaDOWNSIDE.clear();
    d_curvesThickDOWNSIDE.clear();
    d_curvesNBDOWNSIDE.clear();
    d_curvesSumAreaDOWNSIDE.clear();
}


void MainWindow::plot3dclosed()
{
    show3dPlot->setChecked(false);
}
void MainWindow::setupProject()
{

//   if (mycore->framemembrans.size()>0) {
//       QMessageBox::StandardButton ret;
//       ret = QMessageBox::warning(this, tr("Application"),
//                    tr("You are about to load a new membrane. All Data will be lost!\n"
//                       "Do you want to save your work?"),
//                    QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
//       if (ret == QMessageBox::Save)
//         { SaveitAs();
//       clear();
//       mycore->clear();
//       }

//       else if (ret == QMessageBox::Discard)
//       {
//           clear();
//           mycore->clear();
//      }
//       else if (ret == QMessageBox::Cancel)
//       {
//         return;
//      }
//   }

   startProject->okay->setDisabled(true);

   startProject->browseTrr->setDisabled(true);

   startProject->pdbPath->clear();
   startProject->trrPath->clear();
   startProject->IndexPath->clear();

   startProject->show();
}


/*new project is created*/
void MainWindow::projectcreated(QString pdb,
                                QString xtc,
                                QString index,
                                int off,
                                int modus,
                                double x,
                                double y,
                                double z,
                                int firstFrame,
                                int stride,
                                int lastFrame)
{
    clear();
    coreHashList.insert(next_memID, new core());


    if(index !="")
    {
        indextree->intlist = &coreHashList[next_memID]->peptides;
        indextree->show();
        indextree->FillTree(index);
    }
    if(pdb != "")
    {
      coreHashList[next_memID]->setPath(pdb);
      choose=0;
    }
    if(xtc != "")
    {
      coreHashList[next_memID]->setPathTrr(xtc);
      choose = 1;
    }
    coreHashList[next_memID]->setTrrLoadParameters(firstFrame, stride, lastFrame);
    coreHashList[next_memID]->offset = off;
    coreHashList[next_memID]->thickmode = modus;
    BoxX = x;
    BoxY=y;
    BoxZ=z;
    if(index =="")
    {
        startover(next_memID);
    }
}






void MainWindow::setPWSelection(int a)
{
//    Vview->getSelectedNumbers(Upsidenumbers);
//    Vview2->getSelectedNumbers(Downsidenumbers);
    if( a == 0)
    {

        pw->Upsidenumbers = &Upsidenumbers;
        pw->upcritlist = &upcriterias;

    }
    if( a == 1)
    {

        pw->Downsidenumbers = &Downsidenumbers;
        pw->downcritlist = &downcriterias;

    }
}

void MainWindow::downvoroclosed()
{
    showDownside->setChecked(false);
}

void MainWindow::showDownVoro(bool checked)
{
    if (!checked)
       {
        //Vview2->close();
       }
    else{
        //Vview2->show();
        //showDownside->setChecked(true);
       }

}

void MainWindow::updatePlot3dWindow(int a)
{

     plot3dwindow->actualframe = a;
    plot3dwindow->settheFunction();

}

void MainWindow::showPlot3dWindow(bool a, unsigned int memID)
{
    if(a)
    {
    int thesize =coreHashList[memID]->framemembrans.size();
    int answer = 0;
    if(thesize > 5 && doprecalculate == 0)
    {
    QString information = "Precalculation can take up to several minutes and will result in extended memory usage!.\n"
                          "Do you want to display interpolated 3d graphs?.\n"
                          ;
    QMessageBox msgBox;
    //Set text

            //Set predefined icon, icon is show on left side of text.
        msgBox.setIcon(QMessageBox::Question);
            //set inforative text
        msgBox.setInformativeText(information);
            //Add ok and cancel button.
        msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
            //Set focus of ok button
        msgBox.setDefaultButton(QMessageBox::Yes);

    int ret = msgBox.exec();
    switch (ret) {
          case QMessageBox::No:
              // Save was clicked
        answer = 0;
              break;
          case QMessageBox::Yes:
             answer =1;
              break;
          default:
              // should never be reached
              break;
        }
    }else if(thesize <= 5 && doprecalculate == 0 )
    {
        answer=1;
    }

    if(answer ==1)
    {
    QString timestring;
    doprecalculate =1;

    QProgressDialog progress("Precalculating interpolated graphs...", "Abort Copy", 0, thesize, this);
    progress.setCancelButton(nullptr);
    progress.setAutoClose(true);
    progress.setWindowModality(Qt::WindowModal);
    QTime time;
    int tid;
#pragma omp parallel for
      for(int i = 0 ; i < thesize;i++ )
      {
          tid = omp_get_thread_num();
          if(tid == 0)
          {
            time.start();
          }
        coreHashList[memID]->framemembrans[i].calculate3dplots();
        tid = omp_get_thread_num();
        if(tid == 0)
        {
        int f = ((time.elapsed() * (thesize -(i* omp_get_num_threads())) )/1000)/omp_get_num_threads();
        QTime ev1(0,0,0);
        QTime ev = ev1.addSecs(f);
        timestring = ev.toString("hh:mm:ss");
        progress.setLabelText("Processing Data...\n Remaining Time: " + timestring);
        progress.setValue(i*omp_get_num_threads());
        }

       }
      progress.setValue(thesize);

    }else if(doprecalculate ==1)
    {
        int a = controller->getValue();
        plot3dwindow->actualframe = a;
        plot3dwindow->mycore = coreHashList[memID];
        plot3dwindow->settheFunction();
        plot3dwindow->setGeometry(120,120,600,400);
        plot3dwindow->show();
        show3dPlot->setChecked(true);
    }else
    {
        return;
    }

    int a = controller->getValue();
    plot3dwindow->actualframe = a;
    plot3dwindow->mycore = coreHashList[memID];
    plot3dwindow->settheFunction();
    plot3dwindow->setGeometry(120,120,600,400);
    plot3dwindow->show();
    show3dPlot->setChecked(true);
    }else
    {
        //if(plot3dwindow->isVisible())
            plot3dwindow->close();
    }
}



void MainWindow::updatecrit(int side)
{
    if(plotwindow->isVisible())
    {
    if(side==0)
    {



        plotwindow->plotwindow3->setCriteriaData(0);
    }
    if(side==1)
    {



        plotwindow->plotwindow4->setCriteriaData(1);
    }
}
}




void MainWindow::update2dplottingwindow(int side)
{
    if(side==0)
    {


        plotwindow->plotwindow1->setPlots();
         plotwindow->plotwindow1->activateWindow();
      //  plotwindow->plotwindow3->setCriteriaData(0);
    }
    if(side==1)
    {


        plotwindow->plotwindow2->setPlots();
        //plotwindow->plotwindow4->setCriteriaData(1);
    }

}

void MainWindow::addPlot(int x, unsigned int memID)
{
    QStringList Residues = coreHashList[memID]->Upresidues;


    QStringList Residues2= coreHashList[memID]->Downresidues;

    pw->side = x;
   QList< QHash<QString, QPair <QwtPlotCurve*, QTreeWidgetItem*> >* > plot;
   plot.push_back(&d_curvesAreaUPSIDE);
   plot.push_back(&d_curvesThickUPSIDE);
   plot.push_back(&d_curvesNBUPSIDE);
   plot.push_back(&d_curvesSumAreaUPSIDE);
   plot.push_back(&d_curvesAreaDOWNSIDE);
   plot.push_back(&d_curvesThickDOWNSIDE);
   plot.push_back(&d_curvesNBDOWNSIDE);
   plot.push_back(&d_curvesSumAreaDOWNSIDE);
           pw->setAxes(plot);

    pw->DownsideResidues = Residues2;
    pw->Downsidenumbers = &Downsidenumbers;
    pw->downcritlist = &downcriterias;


    pw->UpsideResidues = Residues;
    pw->Upsidenumbers = &Upsidenumbers;
    pw->upcritlist = &upcriterias;

    pw->mycore = coreHashList[memID];

   // pw->setFrames(controller->framechooser->currentIndex(),framenum);

    pw->setWindowFlags(Qt::Window);

    pw->setBaseSize(200,300);

    pw->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    pw->show();

    pw->setVal();



}

void MainWindow::tableclosed()
{
    showtableAct->setChecked(false);
}

void MainWindow::propertiesclosed()
{
    propertiesAct->setChecked(false);
}




void MainWindow::showManual()
{
    // Open manual in a webbrowser of your choice
    QDesktopServices::openUrl(QUrl("file:///usr/share/aplvoro/manual/manual/APL_VORO_Manual.html", QUrl::TolerantMode));
}

/*
 *Setup the GUI END
 *
 *
 */


void MainWindow::addcore(core &c)
{
    coreHashList.insert(next_memID, &c);
    next_memID++;
    add_widget_to_list();
}

void MainWindow::add_widget_to_list()
{
    QListWidgetItem *new_list_item = new QListWidgetItem(openMembranesList);
    MembraneHandlerWidget *new_membrane_handler = new MembraneHandlerWidget(next_memID);
    new_list_item->setSizeHint(new_membrane_handler->sizeHint());
    openMembranesList->addItem(new_list_item);
    openMembranesList->setItemWidget(new_list_item, new_membrane_handler);
    connect(new_membrane_handler, SIGNAL(signal_voronoi_view(unsigned int)), this, SLOT(show_voronoi_view(unsigned int)));
    connect(new_membrane_handler, SIGNAL(signal_averages_view(unsigned int)), this, SLOT(show_averages_table(unsigned int)));
    connect(new_membrane_handler, SIGNAL(signal_2d_view(unsigned int)), this, SLOT(show_2d_plot(unsigned int)));
}

void MainWindow::setProteinoptions(int vdw, double upright, double downright, unsigned int memID)
{
    coreHashList[memID]->vdwcheck = vdw;
    coreHashList[memID]->uprighttpm = upright;
    coreHashList[memID]->downrighttpm = downright;
    startover(memID);

}

void MainWindow::startover(unsigned int memID)
{


    moleculeTree->moleculeTree->clear();
    if( coreHashList[memID]->getcontent())
    {
      moleculeTree->FillTree(coreHashList[memID]->mlist);
    }
    if(startProject->isVisible())
        startProject->close();

    mytree->show();

    mytree->setGeometry(120,120,400,500);
}


void MainWindow::toggleAntialiasing()
{
    bool checked = antialiasingAct->isChecked();
    antialiasingAct->isChecked();
}


void MainWindow::showtable()
{     bool checked = showtableAct->isChecked();
      if (checked == true)
      {

          tables->show();

     }
      else
          tables->hide();
}



void MainWindow::display_fromTerminal(std::vector<Atom> &atomlist,float box_x,float box_y,float box_z, int val)
{
    BoxX = double(box_x);
    BoxY = double(box_y);
    BoxZ = double(box_z);
    choose = val;
    if(choose == 0)
    {
        //mycore->makeWorkingSet(&atomlist,BoxX,BoxY,BoxZ) ;
    }
    else
    {
        QProgressDialog progress(this);
        progress.setWindowModality(Qt::WindowModal);
        progress.setLabelText("reading trajectory..");
        progress.setCancelButton(nullptr);
        //  progress.show();
        //mycore->makeWorkingSetTrr(&atomlist,BoxX,BoxY,BoxZ) ;
        progress.cancel();
    }


    QString timestring;
    QProgressDialog progress("Processing Data...","Abort", 0, mycore->framemembrans.size(), this);
    progress.setCancelButton(nullptr);
    progress.setAutoClose(true);


    progress.setWindowModality(Qt::WindowModal);
    QTime time;
    int tid;
    int size = mycore->framemembrans.size();

    #pragma omp parallel for
    for(int i = 0 ; i< size; i++)
    {
        tid = omp_get_thread_num();
        if(tid == 0)
        {
            time.start();
        }

        mycore->framemembrans[i].makeVoronoi(mycore->offset,mycore->thickmode, mycore->vdwcheck, mycore->uprighttpm, mycore->downrighttpm);

        tid = omp_get_thread_num();
        if(tid == 0)
        {
            int f = ((time.elapsed() * ((size)-(i* omp_get_num_threads())))/1000)/omp_get_num_threads();
            QTime ev1(0,0,0);
            QTime ev = ev1.addSecs(f);
            timestring = ev.toString("hh:mm:ss");
            progress.setLabelText("Processing Data...\n Remaining Time: " + timestring);
            progress.setValue(i * omp_get_num_threads());

        }
    }

    progress.setValue(size);
    mycore->getAtoms();
//    Vview->selectionTree->makeParents(&mycore->UpLipids, &mycore->peptidenames);
//    Vview2->selectionTree->makeParents(&mycore->DownLipids, &mycore->peptidenames);
    framenum = size-1;
    controller->maxframes = size-1;

    mycore->setGlobals();


    controller->frameSlider->blockSignals(true);

    controller->frameSlider->setMaximum(framenum);

    controller->framechooser->blockSignals(true);

    controller->framechooser->setMaximum(framenum-1);

//    Vview->setCellColorsByType();

//    Vview2->setCellColorsByType();

    tables->avgareasmodeldown->mems = &mycore->framemembrans;

    tables->avgareasmodeldown->Downresidues = &mycore->Downresidues;

    tables->avgareasmodeldown->numbers = &mycore->ALLdownsideAnumbers;

    tables->Downside->setModel(tables->avgareasmodeldown);

    tables->avgareamodelup->mems = &mycore->framemembrans;

    tables->avgareamodelup->Upresidues = &mycore->Upresidues;

    tables->avgareamodelup->numbers = &mycore->ALLupsideAnumbers;

    tables->Upside->setModel(tables->avgareamodelup);

    populateScene(mycore->framemembrans);

//    Vview->view->scene()->clear();

//    Vview2->view->scene()->clear();


//    Vview->setValues(mycore->framemembrans[0].upside->Maxarea,
//                     mycore->framemembrans[0].upside->Minarea,
//                     mycore->maxareaup,
//                     mycore->minareaup,
//                     mycore->framemembrans[0].upside->Maxthick,
//                     mycore->framemembrans[0].upside->Minthick,
//                     mycore->maxthickup,
//                     mycore->minthickup
//                     );
//    Vview2->setValues(mycore->framemembrans[0].downside->Maxarea,
//                     mycore->framemembrans[0].downside->Minarea,
//                     mycore->maxareadown,
//                     mycore->minareadown,
//                     mycore->framemembrans[0].downside->Maxthick,
//                     mycore->framemembrans[0].downside->Minthick,
//                     mycore->maxthickdown,
//                     mycore->minthickdown
//                     );

//    Vview->actuallayer=(mycore->framemembrans[0].upside);
//    Vview->currentframe=0;
//    Vview2->actuallayer=(mycore->framemembrans[0].downside);
//    Vview2->currentframe=0;
//    Vview->FillFirst();
//    Vview2->FillFirst();


    showtableAct->setEnabled(true);

    propertiesAct->setEnabled(true);


    show3dPlot->setEnabled(true);
//    Vview->exportFile->setEnabled(true);
//    Vview2->exportFile->setEnabled(true);
//    Vview->drawleg->setEnabled(true);
//    Vview2->drawleg->setEnabled(true);
//    Vview->gridsel->setEnabled(true);
//    Vview2->gridsel->setEnabled(true);
//    Vview->colorbutton->setEnabled(true);
//    Vview2->colorbutton->setEnabled(true);
//    Vview->coloringmethod->setEnabled(true);
//    Vview2->coloringmethod->setEnabled(true);
    read_selection->setEnabled(true);

    if(framenum >=1)
    {
        show2dPlot->setEnabled(true);

        controller->play->setEnabled(true);
        controller->pause->setEnabled(true);
        controller->frameSlider->setEnabled(true);
        controller->framechooser->setEnabled(true);
    }


    controller->frameSlider->blockSignals(false);
    controller-> framechooser->blockSignals(false);
    QPoint P= pos();

    move(P.rx()+2,P.ry()+2);
//    Vview->coloringmethod->setEnabled(true);
//    Vview->colorbutton->setEnabled(true);
//    Vview->imgexport->setEnabled(true);
//    Vview->gridsel->setEnabled(true);

//    Vview2->coloringmethod->setEnabled(true);
//    Vview2->colorbutton->setEnabled(true);
//    Vview2->imgexport->setEnabled(true);
//    Vview2->gridsel->setEnabled(true);
}


void MainWindow::getSites()
{

    QTreeWidgetItemIterator it(moleculeTree->moleculeTree);
    std::vector<Atom> atomlist;
    while(*it)
    {
        if((*it)->checkState(2)==Qt::Checked)
        {
            Atom mya;
            std::string atomname = ((*it)->text(0)).toStdString();
            std::string resname = ((*it)->parent()->text(0)).toStdString();
            QString thenewName = ((*it)->parent()->text(0));
            if( ! names.contains( thenewName ) )
            {
                names << thenewName;
            }
            mya.setName(atomname.c_str());
            mya.setResname(resname.c_str());

            atomlist.push_back(mya);
         }

        it++;
    }
    mytree->close();

    if(choose == 0)
    {
        coreHashList[next_memID]->makeWorkingSet(&atomlist,BoxX,BoxY,BoxZ) ;
    }
    else
    {
        QProgressDialog progress(this);
        progress.setWindowModality(Qt::WindowModal);
        progress.setLabelText("reading trajectory..");
        progress.setCancelButton(nullptr);
        //  progress.show();
        coreHashList[next_memID]->makeWorkingSetTrr(&atomlist,BoxX,BoxY,BoxZ) ;
        progress.cancel();
    }


    QString timestring;
    QProgressDialog progress("Processing Data...","Abort", 0, coreHashList[next_memID]->framemembrans.size(), this);
    progress.setCancelButton(nullptr);
    progress.setAutoClose(true);
    progress.setWindowModality(Qt::WindowModal);
    QTime time;
    int tid;
    int size = coreHashList[next_memID]->framemembrans.size();
    coreHashList[next_memID]->set_sync_frames(0, unsigned(size-1));

    #pragma omp parallel for
    for(int i = 0 ; i< size; i++)
    {
        tid = omp_get_thread_num();
        if(tid == 0)
        {
            time.start();
        }

        coreHashList[next_memID]->framemembrans[i].makeVoronoi(coreHashList[next_memID]->offset,
                                                               coreHashList[next_memID]->thickmode,
                                                               coreHashList[next_memID]->vdwcheck,
                                                               coreHashList[next_memID]->uprighttpm,
                                                               coreHashList[next_memID]->downrighttpm);

        tid = omp_get_thread_num();
        if(tid == 0)
        {
            int f = ((time.elapsed() * ((size)-(i* omp_get_num_threads())))/1000)/omp_get_num_threads();
            QTime ev1(0,0,0);
            QTime ev = ev1.addSecs(f);
            timestring = ev.toString("hh:mm:ss");
            progress.setLabelText("Processing Data...\n Remaining Time: " + timestring);
            progress.setValue(i * omp_get_num_threads());
        }
    }

    progress.setValue(size);
    coreHashList[next_memID]->getAtoms();

//    Vview->selectionTree->makeParents(&coreHashList[next_memID]->UpLipids, &coreHashList[next_memID]->peptidenames);
//    Vview2->selectionTree->makeParents(&coreHashList[next_memID]->DownLipids, &coreHashList[next_memID]->peptidenames);



//    Vview->setCellColorsByType();

//    Vview2->setCellColorsByType();


//    (*TableList[next_memID])[0]->avgareasmodeldown->mems = &coreHashList[next_memID]->framemembrans;

//    (*TableList[next_memID])[0]->avgareasmodeldown->Downresidues = &coreHashList[next_memID]->Downresidues;

//    (*TableList[next_memID])[0]->avgareasmodeldown->numbers = &coreHashList[next_memID]->ALLdownsideAnumbers;

//    (*TableList[next_memID])[0]->Downside->setModel(tables->avgareasmodeldown);

//    (*TableList[next_memID])[0]->avgareamodelup->mems = &coreHashList[next_memID]->framemembrans;

//    (*TableList[next_memID])[0]->avgareamodelup->Upresidues = &coreHashList[next_memID]->Upresidues;

//    (*TableList[next_memID])[0]->avgareamodelup->numbers = &coreHashList[next_memID]->ALLupsideAnumbers;

//    (*TableList[next_memID])[0]->Upside->setModel(tables->avgareamodelup);

    populateScene(coreHashList[next_memID]->framemembrans);

//    Vview->view->scene()->clear();

//    Vview2->view->scene()->clear();


//    Vview->setValues(coreHashList[next_memID]->framemembrans[0].upside->Maxarea,
//                     coreHashList[next_memID]->framemembrans[0].upside->Minarea,
//                     coreHashList[next_memID]->maxareaup,
//                     coreHashList[next_memID]->minareaup,
//                     coreHashList[next_memID]->framemembrans[0].upside->Maxthick,
//                     coreHashList[next_memID]->framemembrans[0].upside->Minthick,
//                     coreHashList[next_memID]->maxthickup,
//                     coreHashList[next_memID]->minthickup
//                     );
//    Vview2->setValues(coreHashList[next_memID]->framemembrans[0].downside->Maxarea,
//                     coreHashList[next_memID]->framemembrans[0].downside->Minarea,
//                     coreHashList[next_memID]->maxareadown,
//                     coreHashList[next_memID]->minareadown,
//                     coreHashList[next_memID]->framemembrans[0].downside->Maxthick,
//                     coreHashList[next_memID]->framemembrans[0].downside->Minthick,
//                     coreHashList[next_memID]->maxthickdown,
//                     coreHashList[next_memID]->minthickdown
//                     );

//    Vview->actuallayer=(coreHashList[next_memID]->framemembrans[0].upside);
//    Vview2->actuallayer=(coreHashList[next_memID]->framemembrans[0].downside);
//    Vview->currentframe=0;
//    Vview2->currentframe=0;
//    Vview->FillFirst();
//    Vview2->FillFirst();


    showtableAct->setEnabled(true);

    propertiesAct->setEnabled(true);


    show3dPlot->setEnabled(true);

    read_selection->setEnabled(true);

    if(framenum >=1)
    {
        show2dPlot->setEnabled(true);
        controller->play->setEnabled(true);
        controller->pause->setEnabled(true);
        controller->frameSlider->setEnabled(true);
        controller->framechooser->setEnabled(true);
    }


    framenum = size-1;
    controller->maxframes = size-1;
    coreHashList[next_memID]->setGlobals();
    controller->frameSlider->blockSignals(true);
    controller->frameSlider->setMaximum(framenum);
    controller->framechooser->blockSignals(true);

    controller->framechooser->setMaximum(framenum);
    controller->frameSlider->blockSignals(false);
    controller-> framechooser->blockSignals(false);

    QPoint P= pos();

    move(P.rx()+2,P.ry()+2);

    add_widget_to_list();
    next_memID++;
}


void MainWindow::populateScene(QHash<int,Membran> framemems)
{
    for(int i = 0; i < framemems.size(); i++)
    {
        framenum =i;
//        Vview->view->scenes.insert(i,(framemems[i].upside));
//        Vview2->view->scenes.insert(i,(framemems[i].downside));
    }
}


void MainWindow::clear()
{
    run->setDisabled(true);
    controller->play->setDisabled(true);
    controller->pause->setDisabled(true);
    controller->frameSlider->setDisabled(true);
    controller->framechooser->setDisabled(true);
    tables->clear();
//    Vview2->selectionTree->clear();
//    Vview->selectionTree->clear();
    framenum = 0;
//    Vview->view->clear();
//    Vview2->view->clear();
    //Vview->RCList.clear();
    //Vview2->RCList.clear();
    //Vview->ACList.clear();
    //Vview->ACList.clear();
}


void MainWindow::selectionMade()
{
      QTreeWidgetItemIterator it (moleculeTree->moleculeTree,QTreeWidgetItemIterator::All);
      while(*it)
      {
          if((*it)->checkState(2)==Qt::Checked)
          {
              run->setEnabled(true);
              return;
          }
          run->setEnabled(false);
          it++;
      }
}


void MainWindow::show_2D_plottingWindow(bool a)
{

    if(a)
    {
        plotwindow->xvalue = mycore->framemembrans.size();
        plotwindow->minareaup = mycore->minareaup;
        plotwindow->maxareaup = mycore->maxareaup;
        plotwindow->minareadown = mycore->minareadown;
        plotwindow->maxareadown = mycore->maxareadown;
        plotwindow->minthickup = mycore->minthickup;
        plotwindow->maxthickup = mycore->maxthickup;
        plotwindow->minthickdown = mycore->minthickdown;
        plotwindow->maxthickdown = mycore->maxthickdown;
        plotwindow->plotwindow3->criteria = &upcriterias;
        plotwindow->plotwindow4->criteria = &downcriterias;
        plotwindow->plotwindow3->mems = &mycore->framemembrans;
        plotwindow->plotwindow4->mems = &mycore->framemembrans;
        QList< QHash<QString, QPair <QwtPlotCurve*, QTreeWidgetItem*> >* > plot;
        plot.push_back(&d_curvesAreaUPSIDE);
        plot.push_back(&d_curvesThickUPSIDE);
        plot.push_back(&d_curvesSumAreaUPSIDE);
        plot.push_back(&d_curvesAreaDOWNSIDE);
        plot.push_back(&d_curvesThickDOWNSIDE);
        plot.push_back(&d_curvesSumAreaDOWNSIDE);

        plotwindow->setAxis(plot);
        plotwindow->show();
        plotwindow->plotwindow1->setPlots();
        plotwindow->plotwindow2->setPlots();
        plotwindow->plotwindow3->setCriteriaData(1);
        plotwindow->plotwindow4->setCriteriaData(0);
        show2dPlot->setChecked(true);
    }
    else
    {
        plotwindow->close();
        show2dPlot->setChecked(false);
    }
}


void MainWindow::showProperties(bool checked)
{
    // getTreeSelections();
    if(checked)
    {
//    Vview->getSelectedNumbers(Upsidenumbers);
//    Vview2->getSelectedNumbers(Downsidenumbers);
    PropertiesTables->updatedat(&(mycore->framemembrans[controller->framechooser->value()]),Upsidenumbers, Downsidenumbers);
    PropertiesTables->show();
    }
    else
    {
        PropertiesTables->close();
    }
}


void MainWindow::showActualFrameProps()
{

//    Vview->getSelectedNumbers(Upsidenumbers);
//    Vview2->getSelectedNumbers(Downsidenumbers);
    PropertiesTables->updatedat(&(mycore->framemembrans[controller->framechooser->value()]),Upsidenumbers, Downsidenumbers);
    // PropertiesTables->show();
}


/*
 * fills the resulttree with data from the selected frame.
 *
 *
*/
void MainWindow::showSelectedFrameProps()
{
//    Vview->getSelectedNumbers(Upsidenumbers);
//    Vview2->getSelectedNumbers(Downsidenumbers);
    PropertiesTables->updatedat(&(mycore->framemembrans[controller->framechooser->value()]), Upsidenumbers, Downsidenumbers);
}


void MainWindow::setColoringMethod()
{

    int actualframenum = controller->getValue();
    for (int i = 0; i < VoronoiList.length(); i++)
    {
        update_voronoi(VoronoiList[i]);
    }

    update_table_data();
    plotwindow->setMarker(actualframenum);

    if(plot3dwindow->isVisible())
    {
        updatePlot3dWindow(actualframenum);
    }
    if(PropertiesTables->isVisible())
        showActualFrameProps();
}


void MainWindow::SaveitAs()
{
    QString filename = QFileDialog::getSaveFileName(this,tr("Save File"),"untitled.apl");
    if (filename.isEmpty())
        return;

    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly))
        return;

    QDataStream out(&file);
    out<<*mycore;
}


void MainWindow::LoadSaved()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("Open APL file"),
                                                    "/home",
                                                    tr("APL (*.apl)"));
    if (fileName.isEmpty())
        return;

    clear();
    mycore->clear();

    QFile file(fileName);
    file.open(QIODevice::ReadOnly);
    QDataStream in(&file);
    in>>*mycore;
    file.close();
    // reloadFromSaved();
}


void MainWindow::read_selection_file()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("Open selection index file"),
                                                    "/home",
                                                    tr("INDEX (*.ndx)"));
    if (fileName.isEmpty())
        return;
    QFile index_file(fileName);
    index_parser *ip = new index_parser(index_file);
    if(mycore->selectionIndex.size()>0)
        mycore->selectionIndex.clear();
    QHash<int,QList<int> > *intlist = &(mycore->selectionIndex);

    ip->get_index_selection(intlist,
                            index_file,
                            mycore->framemembrans.size());
    delete(ip);
    mycore->setPreselection();
}




void MainWindow::closeEvent(QCloseEvent *event)
{
     if (maybeSave())
         event->accept();
     else
         event->ignore();
}

bool MainWindow::maybeSave()
{
    if (mycore->framemembrans.size()>0)
    {
        QMessageBox::StandardButton ret;
        ret = QMessageBox::warning(this, tr("Application"),
                  tr("You are about to close this application.\n"
                     "Do you want to close?"),
                   QMessageBox::Ok | QMessageBox::Cancel);
        if (ret == QMessageBox::Ok)
            return true;
        else if (ret == QMessageBox::Cancel)
            return false;
    }
    return true;
}


bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == controller->frameSlider)
    {
        if (event->type() == QEvent::KeyPress)
        {
            QKeyEvent *keyEvent = static_cast<QKeyEvent*>(event);
            if(keyEvent->key()== Qt::Key_Left)
            {
                if(controller->frameSlider->value()< framenum)
                {
                controller->frameSlider->setValue(controller->frameSlider->value()+1);
                controller-> frameSlider->setFocus();
                return true;
                }
            }
            else if(keyEvent->key()== Qt::Key_Right)
            {
                if(controller->frameSlider->value() > 0)
                {
                controller-> frameSlider->setValue(controller->frameSlider->value()-1);
                controller-> frameSlider->setFocus();
                return true;
                }
            }
        }
    }
    else if (obj == controller->speedSlider)
    {
        if (event->type() == QEvent::KeyPress)
        {
            QKeyEvent *keyEvent = static_cast<QKeyEvent*>(event);

            if(keyEvent->key()== Qt::Key_Left)
            {
                controller->speedSlider->setValue(controller->speedSlider->value()+100);
                controller->speedSlider->setFocus();
                return true;
            }
            else if(keyEvent->key()== Qt::Key_Right)
            {
               controller->speedSlider->setValue(controller->speedSlider->value()-100);
               controller->speedSlider->setFocus();
               return true;
            }
        }
    }
    else {
        return QMainWindow::eventFilter(obj, event);
         }
    return QMainWindow::eventFilter(obj, event);
}



void MainWindow::aboutdialog()
{
    QMessageBox msgBox;
    msgBox.setText("About APL@Voro");
    msgBox.setInformativeText("Copyright (c) Gunther Lukat 2013.\n"
                              "This program is free software: you can redistribute it and/or modify"
                              "it under the terms of the GNU General Public License as published by"
                              " the Free Software Foundation, either version 3 of the License, or"
                              "(at your option) any later version.\n"
                                 "This program is distributed in the hope that it will be useful, "
                                 "but WITHOUT ANY WARRANTY; without even the implied warranty of"
                                 " MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the"
                                 " GNU General Public License for more details.\n "

                                 "You should have received a copy of the GNU General Public License"
                                 "along with this program.  If not, see <http://www.gnu.org/licenses/>."
                              "\n"
                              "Third party libraries are: \n"
                              "\n"
                              "xdrlib (1.1.1) Copyright (c) Erik Lindahl, David van der Spoel 2003,2004. Coordinate compression (c) by Frans van Hoesel. GPLv3"
                              "\n"
                              "APL@voro is based in part on the work of the Qwt project (http://qwt.sf.net)"
                              "\n"
                              "APL@voro is based in part on the work of the QwPlot3D project.(The OSX Version of APL@Voro includes the static qwtplot3d library with slight modifications to match the OSX OpenGL headers.)");
    msgBox.setStandardButtons(QMessageBox::Ok);
    msgBox.setDefaultButton(QMessageBox::Ok);
    msgBox.setIconPixmap(QPixmap(":pixmaps/64x64/aplvoro.png"));
    msgBox.exec();

}

void MainWindow::show_voronoi_view(unsigned int memID)
{
    Voronoiview *new_voronoi_view = new Voronoiview(memID);
    addDockWidget(Qt::TopDockWidgetArea, new_voronoi_view);

    new_voronoi_view->setWindowTitle("Voronoi-View");

    new_voronoi_view->criterias = &upcriterias;

    new_voronoi_view->side = 0;

    new_voronoi_view->set_core(coreHashList[memID]);
    new_voronoi_view->selectionTree->makeParents(&coreHashList[memID]->UpLipids, &coreHashList[memID]->peptidenames);
    update_voronoi(new_voronoi_view);
    new_voronoi_view->FillFirst(coreHashList[memID]);

    VoronoiList.append(new_voronoi_view);
    new_voronoi_view->show();
}


void MainWindow::show_averages_table(unsigned int memID)
{
    Tableviewer *new_tableViewer = new Tableviewer(memID);
    addDockWidget(Qt::TopDockWidgetArea, new_tableViewer);
    TableList.append(new_tableViewer);
    this->update_table_data();
}


void MainWindow::show_2d_plot(unsigned int memID)
{
    Plot2DWindow *new_plot = new Plot2DWindow(this);
    addDockWidget(Qt::TopDockWidgetArea, new_plot);
    PlotList.append(new_plot);
}


void MainWindow::update_table_data()
{
    for (int i = 0; i < TableList.length(); i++)
    { 
        unsigned int memID = TableList[i]->get_mem_id();

        // Downside data
        TableList[i]->avgareasmodeldown->mems = &coreHashList[memID]->framemembrans;
        TableList[i]->set_membrane(&coreHashList[memID]->framemembrans);
        TableList[i]->avgareasmodeldown->Downresidues = &coreHashList[memID]->Downresidues;
        TableList[i]->avgareasmodeldown->numbers = &coreHashList[memID]->ALLdownsideAnumbers;
        TableList[i]->Downside->setModel(TableList[i]->avgareasmodeldown);

        // Upside data
        TableList[i]->avgareamodelup->mems = &coreHashList[memID]->framemembrans;
        TableList[i]->avgareamodelup->Upresidues = &coreHashList[memID]->Upresidues;
        TableList[i]->avgareamodelup->numbers = &coreHashList[memID]->ALLupsideAnumbers;
        TableList[i]->Upside->setModel(TableList[i]->avgareamodelup);
    }
}


void MainWindow::update_voronoi(Voronoiview *v)
{
    v->getTreeSelections();
    int actualframenum = controller->getValue();
    unsigned int memID = v->getID();
    unsigned int *sync_frames = coreHashList[memID]->get_sync_frames();
    if (controller->maxframes != 0)
    {
        actualframenum = int(sync_frames[0]) +
                actualframenum * int(sync_frames[1] - sync_frames[0]) / controller->maxframes;
    }
    else {
        actualframenum = 0;
    }

/* The following line adds the selection tree to the view.
 * Causes crash when playing simulation.
 */
//    v->selectionTree->makeParents(&coreHashList[memID]->UpLipids,
//                                  &coreHashList[memID]->peptidenames);

    v->view->actualframenum = actualframenum;
    v->setValues(coreHashList[memID]->framemembrans[actualframenum].upside->Maxarea,
                 coreHashList[memID]->framemembrans[actualframenum].upside->Minarea,
                 coreHashList[memID]->maxareaup,
                 coreHashList[memID]->minareaup,
                 coreHashList[memID]->framemembrans[actualframenum].upside->Maxthick,
                 coreHashList[memID]->framemembrans[actualframenum].upside->Minthick,
                 coreHashList[memID]->maxthickup,
                 coreHashList[memID]->minthickup);

    v->actuallayer = coreHashList[memID]->framemembrans[actualframenum].upside;
    v->currentframe=actualframenum;
    v->UpdateTreeandView();
}
