#include "gui/plot2d/plottingmenuewindow.h"
#include <QDebug>

PlottingMenueWindow::PlottingMenueWindow(QHash<unsigned int, core*> *core_hash_list, QList<selection*> *selections, QWidget *parent)
    : QWidget(parent)
{
    this->selections = selections;
    this->core_hash_list = core_hash_list;
    setWindowTitle("New Plot..");
    project = new QComboBox(this);
    for (QHash<unsigned int, core*>::iterator i = core_hash_list->begin(); i != core_hash_list->end(); i++)
        project->addItem(i.value()->name(), i.key());

    leaflet = new QComboBox(this);
    leaflet->addItem("upside");
    leaflet->addItem("downside");

    Y_Axis = new QComboBox(this);
    Y_Axis->addItem("Avg. Area");
    Y_Axis->addItem("Avg. Thickness");
    Y_Axis->addItem("Sum. Area");

    Databox= new QComboBox(this);
    Databox->addItem("All residues", -1);
    for (int i = 0; i < selections->length(); i++)
    {
        if ((*selections)[i]->mem_id == project->currentData().toUInt() && (*selections)[i]->leaflet == leaflet->currentText())
            Databox->addItem("Selection " + QString::number((*selections)[i]->view_id), i);
    }

    thename = new QLineEdit(this);

    color = new QLabel(this);
    mycolor = Qt::red;
    color->setText(mycolor.name());
    color->setPalette(QPalette(mycolor));
    color->setAutoFillBackground(true);
    QPushButton *colorchoose = new QPushButton(this);
    colorchoose->setText("Color");
    connect(colorchoose, SIGNAL(clicked()), this, SLOT(setCOLOR()));

    QFormLayout *formLayout = new QFormLayout;

    formLayout->addRow("Project:", project);
    formLayout->addRow("Leaflet:", leaflet);
    formLayout->addRow(tr("Y-Axis:"), Y_Axis);
    formLayout->addRow(tr("Data:"), Databox);
    formLayout->addRow(color, colorchoose);
    formLayout->addRow(tr("Name"),thename);

    ChooseUpsideFile = new QPushButton(this);
    ChooseUpsideFile->setText("Save");
    closeB = new QPushButton(this);
    closeB->setText("Close");

    QHBoxLayout *buttonField = new QHBoxLayout;
    buttonField->addWidget(closeB);
    buttonField->addWidget(ChooseUpsideFile);

    QVBoxLayout *layout = new QVBoxLayout;
    layout->addLayout(formLayout);
    layout->addLayout(buttonField);

    setLayout(layout);

    connect(ChooseUpsideFile, SIGNAL(clicked()), this, SLOT(chooseDir()));
    connect(closeB, SIGNAL(clicked()), this, SLOT(closeit()));
    connect(leaflet, SIGNAL(currentIndexChanged(QString)), this, SLOT(sideChosen(QString)));
}


void PlottingMenueWindow::sideChosen(QString leaflet_name)
{
    /* Adjust available selections when changing the leaflet.
     */
    Databox->clear();
    Databox->addItem("All residues", -1);
    for (int i = 0; i < selections->length(); i++)
    {
        if ((*selections)[i]->leaflet == leaflet_name && (*selections)[i]->mem_id == project->currentData().toUInt())
            Databox->addItem("Selection " + QString::number((*selections)[i]->view_id), i);
    }
}


void PlottingMenueWindow::change_project()
{
    unsigned int mem_id = project->currentData().toUInt();
    Databox->clear();
    Databox->addItem("All residues", -1);
    for (int i = 0; i < selections->length(); i++)
    {
        if ((*selections)[i]->mem_id == mem_id && (*selections)[i]->leaflet == leaflet->currentText())
            Databox->addItem("Selection " + QString::number((*selections)[i]->view_id), i);
    }
}


//void PlottingMenueWindow::setTimePlotAreaData(int Y_content)
//{
//    QList<int> nums;
//    core *mycore = (*core_hash_list)[project->currentData().toUInt()];
//    const int ArraySize = mycore->framemembrans.size();

//    double X_VAL[ArraySize];
//    double Y_VAL[ArraySize];

//    if (Y_content == 0)  // ALL
//    {
//        for (int j = 0; j < ArraySize; j++)
//        {
//            if (side == 0)  // upside
//            {
//                nums =  mycore->framemembrans[j].leaflets["upside"]->QHside.keys();
//                X_VAL[j] = j;
//                if (Y_Axis->currentIndex() == 0)
//                    Y_VAL[j] = mycore->framemembrans[j].leaflets["upside"]->getAreaForList(nums);
//                if (Y_Axis->currentIndex() == 1)
//                    Y_VAL[j] = mycore->framemembrans[j].leaflets["upside"]->getThickForList(nums);
//                if (Y_Axis->currentIndex() == 2)
//                     Y_VAL[j] = mycore->framemembrans[j].leaflets["upside"]->getSumAreaForList(nums);
//            }
//            if (side ==1)  // downside
//            {
//                X_VAL[j] = j;
//                nums =  mycore->framemembrans[j].leaflets["downside"]->QHside.keys();
//                if (Y_Axis->currentIndex() == 0)
//                     Y_VAL[j] = mycore->framemembrans[j].leaflets["downside"]->getAreaForList(nums);
//                if (Y_Axis->currentIndex() == 1)
//                    Y_VAL[j] = mycore->framemembrans[j].leaflets["downside"]->getThickForList(nums);
//                if (Y_Axis->currentIndex() == 2)
//                    Y_VAL[j] = mycore->framemembrans[j].leaflets["downside"]->getSumAreaForList(nums);
//            }
//        }
//    }
//    if (Y_content == 1) //selection
//    {
//        for (int j=0; j<ArraySize; j++)
//        {
//            if (side ==0)//upside
//            {
//                X_VAL[j] = j;

//                if (Y_Axis->currentIndex() == 0)
//                    Y_VAL[j] = mycore->framemembrans[j].leaflets["upside"]->getAreaForList(*Upsidenumbers);
//                if (Y_Axis->currentIndex() == 1)
//                    Y_VAL[j] = mycore->framemembrans[j].leaflets["upside"]->getThickForList(*Upsidenumbers);
//                if (Y_Axis->currentIndex() == 2)
//                    Y_VAL[j] = mycore->framemembrans[j].leaflets["upside"]->getSumAreaForList(*Upsidenumbers);
//            }
//            if (side ==1)  // downside
//            {
//                X_VAL[j] = j;
//                if (Y_Axis->currentIndex() == 0)
//                    Y_VAL[j] = mycore->framemembrans[j].leaflets["downside"]->getAreaForList(*Downsidenumbers);
//                if (Y_Axis->currentIndex() == 1)
//                    Y_VAL[j] = mycore->framemembrans[j].leaflets["downside"]->getThickForList(*Downsidenumbers);
//                if (Y_Axis->currentIndex() == 2)
//                    Y_VAL[j] = mycore->framemembrans[j].leaflets["downside"]->getSumAreaForList(*Downsidenumbers);
//            }
//        }
//    }

//    if(Y_content > 1 ) //Residue
//    {
//        QStringList tl = Databox->currentText().split(" ");
//        QString theresiduename = tl[1];

//        for( int j=0; j<ArraySize; j++ )
//        {
//            if(side ==0)//upside
//            {
//                X_VAL[j] = j;
//                if (Y_Axis->currentIndex() == 0)
//                    Y_VAL[j] = mycore->framemembrans[j].leaflets["upside"]->getAreaForResidue(theresiduename);
//                if (Y_Axis->currentIndex() == 1)
//                    Y_VAL[j] = mycore->framemembrans[j].leaflets["upside"]->getThickForResidue(theresiduename);
//                if (Y_Axis->currentIndex() == 2)
//                    Y_VAL[j] = mycore->framemembrans[j].leaflets["upside"]->getSumAreaForResidue(theresiduename);
//            }
//            if(side ==1)  // downside
//            {
//                X_VAL[j] = j;
//                if (Y_Axis->currentIndex() == 0)
//                    Y_VAL[j] = mycore->framemembrans[j].leaflets["downside"]->getAreaForResidue(theresiduename);
//                if (Y_Axis->currentIndex() == 1)
//                    Y_VAL[j] = mycore->framemembrans[j].leaflets["downside"]->getThickForResidue(theresiduename);
//                if (Y_Axis->currentIndex() == 2)
//                    Y_VAL[j] = mycore->framemembrans[j].leaflets["downside"]->getSumAreaForResidue(theresiduename);
//            }
//        }
//    }
//    QString graphname = thename->text();
//    QwtPlotCurve *d_curve = new QwtPlotCurve(graphname);
//    d_curve->setRenderHint(QwtPlotItem::RenderAntialiased);
//    d_curve->setPen(QPen(mycolor));
//    d_curve->setSamples(X_VAL, Y_VAL, ArraySize);

//    QTreeWidgetItem *item = new QTreeWidgetItem;
//    item->setFlags(Qt::ItemIsEnabled|Qt::ItemIsUserCheckable|Qt::ItemIsSelectable);
//    item->setCheckState(1, Qt::Unchecked);
//    item->setText(0, graphname);
//    item->setBackground(0,mycolor);

//    if(side == 0)
//    {
//        if(Y_Axis->currentIndex() == 0)
//        {
//            d_curve->setYAxis(QwtPlot::yLeft);
//            d_curvesAreaUPSIDE->insert(graphname,qMakePair(d_curve,item));
//        }
//        if(Y_Axis->currentIndex() == 1)
//        {
//            d_curvesThickUPSIDE->insert(graphname,qMakePair(d_curve,item));
//            d_curve->setYAxis(QwtPlot::yRight);
//        }
//        if(Y_Axis->currentIndex() == 2)
//        {
//            d_curve->setYAxis(QwtPlot::yLeft);
//            d_curvesSumAreaUPSIDE->insert(graphname,qMakePair(d_curve,item));
//        }
//    }

//    if(side == 1)
//    {
//        if(Y_Axis->currentIndex() == 0)
//        {
//            d_curve->setYAxis(QwtPlot::yLeft);
//            d_curvesAreaDOWNSIDE->insert(graphname,qMakePair(d_curve, item));
//        }
//        if(Y_Axis->currentIndex() == 1)
//        {
//            d_curve->setYAxis(QwtPlot::yRight);
//            d_curvesThickDOWNSIDE->insert(graphname,qMakePair(d_curve, item));
//        }
//        if(Y_Axis->currentIndex() == 2)
//        {
//            d_curve->setYAxis(QwtPlot::yLeft);
//            d_curvesSumAreaDOWNSIDE->insert(graphname,qMakePair(d_curve, item));
//        }
//    }
//}


//void PlottingMenueWindow::createTimePlot()
//{
//    setTimePlotAreaData(Databox->currentIndex());
//    emit plotcreated(side);
//}


bool PlottingMenueWindow::valid()
{
    return true;
//    bool  alpha = true;
//    if(Databox->currentIndex() == 1)
//    {
//        if(side == 0 && Upsidenumbers->size() == 0)
//        {
//            QMessageBox msgBox;
//            msgBox.setText("There is no current Selection");
//            msgBox.exec();
//            alpha = false;
//        }
//        if(side == 1 && Downsidenumbers->size() == 0)
//        {
//            QMessageBox msgBox;
//            msgBox.setText("There is no current Selection");
//            msgBox.exec();
//            alpha = false;
//        }
//    }
//    if(thename->text().isEmpty())
//    {
//        QMessageBox msgBox;
//        msgBox.setText("Please enter a name for the graph.");
//        msgBox.exec();
//        alpha = false;
//    }
//    if(!thename->text().isEmpty())
//    {
//        QString name = thename->text();
//        if(side == 0)
//        {
//            if(Y_Axis->currentIndex() == 0 && d_curvesAreaUPSIDE->find(name) != d_curvesAreaUPSIDE->end())
//            {
//                QMessageBox msgBox;
//                msgBox.setText("There is already a graph with this name.");
//                msgBox.exec();
//                alpha = false;
//            }
//            if(Y_Axis->currentIndex() == 1 && d_curvesThickUPSIDE->find(name) != d_curvesThickUPSIDE->end())
//            {
//                QMessageBox msgBox;
//                msgBox.setText("There is already a graph with this name.");
//                msgBox.exec();
//                alpha = false;
//            }
//            if(Y_Axis->currentIndex() == 2 && d_curvesNBUPSIDE->find(name) != d_curvesNBUPSIDE->end())
//            {
//                QMessageBox msgBox;
//                msgBox.setText("There is already a graph with this name.");
//                msgBox.exec();
//                alpha = false;
//            }
//            if(Y_Axis->currentIndex() == 3 &&  d_curvesSumAreaUPSIDE->find(name) != d_curvesSumAreaUPSIDE->end())
//            {
//                QMessageBox msgBox;
//                msgBox.setText("There is already a graph with this name.");
//                msgBox.exec();
//                alpha = false;
//            }
//        }
//        if(side == 1)
//        {
//            if(Y_Axis->currentIndex() == 0 && d_curvesAreaDOWNSIDE->find(name) != d_curvesAreaDOWNSIDE->end() )
//            {
//                QMessageBox msgBox;
//                msgBox.setText("There is already a graph with this name.");
//                msgBox.exec();
//                alpha = false;
//            }
//            if(Y_Axis->currentIndex() == 1 && d_curvesThickDOWNSIDE->find(name) != d_curvesThickDOWNSIDE->end())
//            {
//                QMessageBox msgBox;
//                msgBox.setText("There is already a graph with this name.");
//                msgBox.exec();
//                alpha = false;
//            }
//            if(Y_Axis->currentIndex() == 2 && d_curvesNBDOWNSIDE->find(name) != d_curvesNBDOWNSIDE->end())
//            {
//                QMessageBox msgBox;
//                msgBox.setText("There is already a graph with this name.");
//                msgBox.exec();
//                alpha = false;
//            }
//            if(Y_Axis->currentIndex() == 3 &&  d_curvesSumAreaDOWNSIDE->find(name) != d_curvesSumAreaDOWNSIDE->end())
//            {
//                QMessageBox msgBox;
//                msgBox.setText("There is already a graph with this name.");
//                msgBox.exec();
//                alpha = false;
//            }
//        }
//    }
//    return alpha;
}


void PlottingMenueWindow::chooseDir()
{
    if(valid())
    {
        emit create_plot(project->currentData().toUInt(),
                         leaflet->currentText(),
                         thename->text(),
                         mycolor,
                         Y_Axis->currentIndex(),
                         Databox->currentData().toInt());
        close();
    }
}


void PlottingMenueWindow::closeit()
{
   close();
}


void PlottingMenueWindow::setAxes(QList<QHash<QString, QPair <QwtPlotCurve*, QTreeWidgetItem*> >* > &plots)
{
    d_curvesAreaUPSIDE      = plots[0];
    d_curvesThickUPSIDE     = plots[1];
    d_curvesNBUPSIDE        = plots[2];
    d_curvesSumAreaUPSIDE   = plots[3];
    d_curvesAreaDOWNSIDE    = plots[4];
    d_curvesThickDOWNSIDE   = plots[5];
    d_curvesNBDOWNSIDE      = plots[6];
    d_curvesSumAreaDOWNSIDE = plots[7];
}


void PlottingMenueWindow::setCOLOR()
{
    mycolor = QColorDialog::getColor(Qt::red, this);

    if (mycolor.isValid())
    {
        color->setText(mycolor.name());
        color->setPalette(QPalette(mycolor));
        color->setAutoFillBackground(true);
    }
}


void PlottingMenueWindow::setName()
{
    thename->setText(Databox->currentText());
}
