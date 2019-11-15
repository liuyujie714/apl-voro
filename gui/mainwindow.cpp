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

    doprecalculate = 0;
    framenum = 0;
    next_memID = 0;

    menuBar = new QMenuBar(this);

    pw = new PlottingMenueWindow();
    pw->setWindowFlags(Qt::Window |  Qt::WindowStaysOnTopHint);

    central_dock_area = new QMainWindow();
    central_dock_area->setDockOptions(QMainWindow::AllowNestedDocks|QMainWindow::AllowTabbedDocks|QMainWindow::AnimatedDocks);
    central_dock_area->setCentralWidget(nullptr);
    setCentralWidget(central_dock_area);

    controller= new controllerWidget(nullptr);
    QDockWidget *controller_dock = new QDockWidget(this);
    controller_dock->setFeatures(QDockWidget::NoDockWidgetFeatures);
    controller_dock->setAllowedAreas(Qt::BottomDockWidgetArea);
    controller_dock->setWidget(controller);
    addDockWidget(Qt::BottomDockWidgetArea, controller_dock);

    openMembranesList = new QListWidget();
    QDockWidget *open_mem_dock = new QDockWidget(this);
    open_mem_dock->setFeatures(QDockWidget::NoDockWidgetFeatures);
    open_mem_dock->setAllowedAreas(Qt::LeftDockWidgetArea);
    open_mem_dock->setWidget(openMembranesList);
    addDockWidget(Qt::LeftDockWidgetArea, open_mem_dock);

    setupMenue();

    setupConnections();
}


void MainWindow::setupMenue()
{
    openAct = new QAction(tr("&New"),this);
    openAct->setShortcuts(QKeySequence::New);
    openAct->setStatusTip(tr("Open a Coordinate File"));

    quit = new QAction(tr("&Quit"),this);
    quit->setShortcuts(QKeySequence::Close);

    read_selection = new QAction(tr("&Load selection index(.ndx)"),this);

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

    filemenu = new QMenu("&File",menuBar);
    filemenu->addAction(openAct);
    filemenu->addAction(quit);
    filemenu->addAction(read_selection);
    read_selection->setEnabled(false);
    menuBar->addMenu(filemenu);

    optionmenu = new QMenu("&Options",menuBar);
    menuBar->addMenu(optionmenu);

    windowmenu = new QMenu("&Window",menuBar);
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

    setMenuBar(menuBar);
}


void MainWindow::setupConnections()
{
    connect(openAct,SIGNAL(triggered()),this,SLOT(setupProject()));
    connect(about,SIGNAL(triggered()),this,SLOT(aboutdialog()));
    connect(read_selection,SIGNAL(triggered()),this,SLOT(read_selection_file()));
    connect(quit,SIGNAL(triggered()),this,SLOT(close()));
    connect(controller,SIGNAL(needredraw()),this,SLOT(setColoringMethod()));
    connect(manualhelp,SIGNAL(triggered()),this,SLOT(showManual()));
    connect(show2dPlot,SIGNAL(toggled(bool)),this,SLOT(show_2D_plottingWindow(bool)));
    connect(pw,SIGNAL(getSelection(int)),this,SLOT(setPWSelection(int)));
    connect(pw,SIGNAL(plotcreated(int)),this,SLOT(update2dplottingwindow(int)));
}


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
    Projectwindow *project_window = new Projectwindow(this);
    project_window->show();
    connect(project_window->page(2), SIGNAL(project_setup_done(setup_parameters)), this, SLOT(create_project(setup_parameters)));
}


void MainWindow::create_project(setup_parameters setup_params)
{
    coreHashList.insert(next_memID, new core(setup_params));

    int size = coreHashList[next_memID]->framemembrans.size();
    framenum = size - 1;
    propertiesAct->setEnabled(true);
    show3dPlot->setEnabled(true);
    read_selection->setEnabled(true);
    if(framenum >= 1)
    {
        show2dPlot->setEnabled(true);
        controller->play->setEnabled(true);
        controller->pause->setEnabled(true);
        controller->frameSlider->setEnabled(true);
        controller->framechooser->setEnabled(true);
    }

    controller->maxframes = size - 1;
    controller->frameSlider->blockSignals(true);
    controller->frameSlider->setMaximum(framenum);
    controller->framechooser->blockSignals(true);
    controller->framechooser->setMaximum(framenum);
    controller->frameSlider->blockSignals(false);
    controller-> framechooser->blockSignals(false);
    QPoint P = pos();
    move(P.rx() + 2, P.ry() + 2);


    QListWidgetItem *new_list_item = new QListWidgetItem(openMembranesList);
    MembraneHandlerWidget *new_membrane_handler = new MembraneHandlerWidget(next_memID);
    new_list_item->setSizeHint(new_membrane_handler->sizeHint());
    openMembranesList->addItem(new_list_item);
    openMembranesList->setItemWidget(new_list_item, new_membrane_handler);
    connect(new_membrane_handler, SIGNAL(signal_voronoi_view(unsigned int)), this, SLOT(show_voronoi_view(unsigned int)));
    connect(new_membrane_handler, SIGNAL(signal_averages_view(unsigned int)), this, SLOT(show_averages_table(unsigned int)));
    connect(new_membrane_handler, SIGNAL(signal_2d_view(unsigned int)), this, SLOT(show_2d_plot()));
    connect(new_membrane_handler, SIGNAL(signal_properties_view(unsigned int)), this, SLOT(show_properties(unsigned int)));
    next_memID++;
}


void MainWindow::setPWSelection(int a)
{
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


void MainWindow::updatePlot3dWindow(int a)
{
    plot3dwindow->actualframe = a;
    plot3dwindow->settheFunction();
}


void MainWindow::showPlot3dWindow(bool a, unsigned int memID)
{
//    if(a)
//    {
//        int thesize =coreHashList[memID]->framemembrans.size();
//        int answer = 0;
//        if(thesize > 5 && doprecalculate == 0)
//        {
//            QString information = "Precalculation can take up to several minutes and will result in extended memory usage!.\n"
//                                  "Do you want to display interpolated 3d graphs?.\n";
//            QMessageBox msgBox;
//            //Set text

//            //Set predefined icon, icon is show on left side of text.
//            msgBox.setIcon(QMessageBox::Question);
//            //set inforative text
//            msgBox.setInformativeText(information);
//            //Add ok and cancel button.
//            msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
//            //Set focus of ok button
//            msgBox.setDefaultButton(QMessageBox::Yes);

//            int ret = msgBox.exec();
//            switch (ret)
//            {
//            case QMessageBox::No:
//                // Save was clicked
//                answer = 0;
//                break;
//            case QMessageBox::Yes:
//                answer =1;
//                break;
//            }
//        }
//        else if(thesize <= 5 && doprecalculate == 0 )
//            answer=1;

//        if(answer ==1)
//        {
//            QString timestring;
//            doprecalculate =1;

//            QProgressDialog progress("Precalculating interpolated graphs...", "Abort Copy", 0, thesize, this);
//            progress.setCancelButton(nullptr);
//            progress.setAutoClose(true);
//            progress.setWindowModality(Qt::WindowModal);
//            QTime time;
//            int tid;
//            #pragma omp parallel for
//            for(int i = 0 ; i < thesize;i++ )
//            {
//                tid = omp_get_thread_num();
//                if(tid == 0)
//                    time.start();
//                coreHashList[memID]->framemembrans[i].calculate3dplots();
//                tid = omp_get_thread_num();
//                if(tid == 0)
//                {
//                    int f = ((time.elapsed() * (thesize -(i* omp_get_num_threads())) )/1000)/omp_get_num_threads();
//                    QTime ev1(0,0,0);
//                    QTime ev = ev1.addSecs(f);
//                    timestring = ev.toString("hh:mm:ss");
//                    progress.setLabelText("Processing Data...\n Remaining Time: " + timestring);
//                    progress.setValue(i*omp_get_num_threads());
//                }
//            }
//            progress.setValue(thesize);
//        }
//        else if(doprecalculate ==1)
//        {
//            int a = controller->getValue();
//            plot3dwindow->actualframe = a;
//            plot3dwindow->mycore = coreHashList[memID];
//            plot3dwindow->settheFunction();
//            plot3dwindow->setGeometry(120,120,600,400);
//            plot3dwindow->show();
//            show3dPlot->setChecked(true);
//        }
//        else
//            return;

//        int a = controller->getValue();
//        plot3dwindow->actualframe = a;
//        plot3dwindow->mycore = coreHashList[memID];
//        plot3dwindow->settheFunction();
//        plot3dwindow->setGeometry(120,120,600,400);
//        plot3dwindow->show();
//        show3dPlot->setChecked(true);
//    }
//    else
//    {
//        //if(plot3dwindow->isVisible())
//        plot3dwindow->close();
//    }
}


void MainWindow::updatecrit(int side)
{
//    if(plotwindow->isVisible())
//    {
//        if(side==0)
//            plotwindow->plotwindow3->setCriteriaData(0);
//        if(side==1)
//            plotwindow->plotwindow4->setCriteriaData(1);
//    }
}


void MainWindow::update2dplottingwindow(int side)
{
//    if(side==0)
//    {
//        plotwindow->plotwindow1->setPlots();
//        plotwindow->plotwindow1->activateWindow();
//    }
//    if(side==1)
//        plotwindow->plotwindow2->setPlots();
}


void MainWindow::addPlot(int x, unsigned int memID)
{
    QStringList Residues = coreHashList[memID]->residues["upside"];
    QStringList Residues2= coreHashList[memID]->residues["downside"];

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

    pw->setWindowFlags(Qt::Window);
    pw->setBaseSize(200,300);
    pw->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    pw->show();
    pw->setVal();
}


void MainWindow::propertiesclosed()
{
    propertiesAct->setChecked(false);
}


void MainWindow::showManual()
{
    // Open manual in your default webbrowser.
    QDesktopServices::openUrl(QUrl("file:///usr/share/aplvoro/manual/manual/APL_VORO_Manual.html", QUrl::TolerantMode));
}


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
    connect(new_membrane_handler, SIGNAL(signal_2d_view(unsigned int)), this, SLOT(show_2d_plot()));
}


void MainWindow::clear()
{
    controller->play->setDisabled(true);
    controller->pause->setDisabled(true);
    controller->frameSlider->setDisabled(true);
    controller->framechooser->setDisabled(true);
    framenum = 0;
}


void MainWindow::show_2D_plottingWindow(bool a)
{
//    if(a)
//    {
//        plotwindow->xvalue = mycore->framemembrans.size();
//        plotwindow->minareaup = mycore->min_area["upside"];
//        plotwindow->maxareaup = mycore->max_area["upside"];
//        plotwindow->minareadown = mycore->min_area["downside"];
//        plotwindow->maxareadown = mycore->max_area["downside"];
//        plotwindow->minthickup = mycore->min_thickness["upside"];
//        plotwindow->maxthickup = mycore->max_thickness["upside"];
//        plotwindow->minthickdown = mycore->min_thickness["downside"];
//        plotwindow->maxthickdown = mycore->max_thickness["downside"];
//        plotwindow->plotwindow3->criteria = &upcriterias;
//        plotwindow->plotwindow4->criteria = &downcriterias;
//        plotwindow->plotwindow3->mems = &mycore->framemembrans;
//        plotwindow->plotwindow4->mems = &mycore->framemembrans;
//        QList< QHash<QString, QPair <QwtPlotCurve*, QTreeWidgetItem*> >* > plot;
//        plot.push_back(&d_curvesAreaUPSIDE);
//        plot.push_back(&d_curvesThickUPSIDE);
//        plot.push_back(&d_curvesSumAreaUPSIDE);
//        plot.push_back(&d_curvesAreaDOWNSIDE);
//        plot.push_back(&d_curvesThickDOWNSIDE);
//        plot.push_back(&d_curvesSumAreaDOWNSIDE);

//        plotwindow->setAxis(plot);
//        plotwindow->show();
//        plotwindow->plotwindow1->setPlots();
//        plotwindow->plotwindow2->setPlots();
//        plotwindow->plotwindow3->setCriteriaData(1);
//        plotwindow->plotwindow4->setCriteriaData(0);
//        show2dPlot->setChecked(true);
//    }
//    else
//    {
//        plotwindow->close();
//        show2dPlot->setChecked(false);
//    }
}


void MainWindow::setColoringMethod()
{
    int actualframenum = controller->getValue();
    for (int i = 0; i < VoronoiList.length(); i++)
        update_voronoi(VoronoiList[i]);

    update_table_data();
//    plotwindow->setMarker(actualframenum);
}


void MainWindow::SaveitAs()
{

}


void MainWindow::LoadSaved()
{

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
    // This bit is broken for the time being
//    if (mycore->framemembrans.size()>0)
//    {
//        QMessageBox::StandardButton ret;
//        ret = QMessageBox::warning(this, tr("Application"),
//                  tr("You are about to close this application.\n"
//                     "Do you want to close?"),
//                   QMessageBox::Ok | QMessageBox::Cancel);
//        if (ret == QMessageBox::Ok)
//            return true;
//        else if (ret == QMessageBox::Cancel)
//            return false;
//    }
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
    else
        return QMainWindow::eventFilter(obj, event);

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
    Voronoiview *new_voronoi_view = new Voronoiview(memID, coreHashList[memID]);
    central_dock_area->addDockWidget(Qt::TopDockWidgetArea, new_voronoi_view);

    new_voronoi_view->setWindowTitle("Voronoi-View");

    new_voronoi_view->side = 0;

    new_voronoi_view->selectionTree->makeParents(&coreHashList[memID]->lipids["upside"], &coreHashList[memID]->peptidenames);
    update_voronoi(new_voronoi_view);
    new_voronoi_view->FillFirst(coreHashList[memID]);

    VoronoiList.append(new_voronoi_view);
    new_voronoi_view->show();
}


void MainWindow::show_averages_table(unsigned int memID)
{
    Tableviewer *new_tableViewer = new Tableviewer(memID);
    central_dock_area->addDockWidget(Qt::TopDockWidgetArea, new_tableViewer);
    TableList.append(new_tableViewer);
    this->update_table_data();
}


void MainWindow::show_2d_plot()
{
    Plot2DWindow *new_plot = new Plot2DWindow(this);
    central_dock_area->addDockWidget(Qt::TopDockWidgetArea, new_plot);
    PlotList.append(new_plot);
}


void MainWindow::show_properties(unsigned int memID)
{
    PropertyWindow *new_property_view = new PropertyWindow(this);

    QList<int> empty;
    new_property_view->updatedat(&coreHashList[memID]->framemembrans[0], empty, empty);
    properties_list.append(new_property_view);
    central_dock_area->addDockWidget(Qt::TopDockWidgetArea, new_property_view);
}


void MainWindow::update_table_data()
{
    for (int i = 0; i < TableList.length(); i++)
    {
        unsigned int memID = TableList[i]->get_mem_id();
        TableList[i]->update(coreHashList[memID]);
    }
}


void MainWindow::update_voronoi(Voronoiview *v)
{
    int actualframenum = controller->getValue();
    unsigned int memID = v->getID();
    unsigned int *sync_frames = coreHashList[memID]->get_sync_frames();
    if (controller->maxframes != 0)
    {
        actualframenum = int(sync_frames[0]) +
                actualframenum * int(sync_frames[1] - sync_frames[0]) / controller->maxframes;
    }
    else
        actualframenum = 0;

    v->view->actualframenum = actualframenum;
    v->currentframe = actualframenum;
    v->UpdateTreeandView();
}
