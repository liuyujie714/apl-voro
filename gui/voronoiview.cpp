#include "voronoiview.h"


Voronoiview::Voronoiview(QWidget *parent)
    : QMainWindow(parent)
{

    useglobalminthick = 0;
    useglobalmaxthick = 0;
    useglobalminarea  = 0;
    useglobalmaxarea  = 0;
    needrecolor = 0;
    exportingwidget = new FramePrinterWidget;

    setContextMenuPolicy(Qt::NoContextMenu);
    cellandTree = new TreeCellModell;
    view = new graphViewer(this);
    view->setEnabled(false);

    view->treeCell = cellandTree;

    //view->RCList = &RCList;
    //view->NCList = NCList;

    toolbar = new QToolBar(this);

    colorbutton = new QToolButton();
    colorbutton->setObjectName(QString::fromUtf8("Color"));
    colorbutton->setIcon(QIcon(QPixmap(":img/ColorOption.png")));
    colorbutton->setText("Color");
    colorbutton->setDisabled(true);
    colorbutton->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);



    connect(colorbutton, SIGNAL(clicked()), SLOT(setColors()));

    imgexport = new QToolButton();
    imgexport->setObjectName(QString::fromUtf8("Image"));
    imgexport->setIcon(QIcon(QPixmap(":img/imagexport.png")));
    imgexport->setText("Image");
    imgexport->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    imgexport->setDisabled(true);




    connect(imgexport, SIGNAL(clicked()),this ,SLOT(exportImage()));

    gridsel = new QToolButton();

    gridsel->setObjectName(QString::fromUtf8("Grid"));
     gridsel->setIcon(QIcon(QPixmap(":img/raster.png")));
    gridsel->setText("Grid");
    gridsel->setCheckable(true);
    gridsel->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    gridsel->setDisabled(true);
    gridsel->setAutoRaise(true);


    drawleg = new QToolButton();

    drawleg->setObjectName(QString::fromUtf8("LEGEND"));
    drawleg->setIcon(QIcon(QPixmap(":img/legende.png")));
    drawleg->setText("Legend");
    drawleg->setCheckable(true);
    drawleg->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    drawleg->setDisabled(true);


   exportFile = new QToolButton();

   exportFile->setObjectName(QString::fromUtf8("XML/TXT"));
    exportFile->setIcon(QIcon(QPixmap(":img/xmltxt.png")));
    exportFile->setText("XML/TXT");

    exportFile->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    exportFile->setDisabled(true);

    connect(exportFile, SIGNAL(clicked()), SLOT(exportDat()));
    connect(gridsel, SIGNAL(toggled(bool)), SLOT(toggleGrid()));
    connect(drawleg, SIGNAL(toggled(bool)), SLOT(showlegend()));

    coloringlabel = new QLabel(toolbar);
    coloringlabel->setText("Coloring Method:");

    toolbar->addWidget(coloringlabel);

    QStringList methods;
    methods.push_back("None");
    methods.push_back("by Residue");
    methods.push_back("by Area");
    methods.push_back("by Neighbors");
    methods.push_back("by Thickness");

    coloringmethod = new QComboBox(toolbar);
    coloringmethod->insertItems(0,methods);
    coloringmethod->setDisabled(true);
    connect(coloringmethod,SIGNAL(currentIndexChanged(int)),this,SLOT(setcoloringMethod()));


    toolbar->addWidget(coloringmethod);
    toolbar->addWidget(imgexport);
    toolbar->addWidget(colorbutton);
    toolbar->addWidget(gridsel);
    toolbar->addWidget(drawleg);
    toolbar->addWidget(exportFile);


    vp = new viewPreferences(*view,coloringmethod->currentIndex(),this);
    vp->setVisible(false);

    connect(vp,SIGNAL(needredraw(int)),this,SLOT(UpdateView()));
    connect(vp,SIGNAL(setglobals(int,int,int,int)),this,SLOT(settingglobals(int,int,int,int)));
    connect(view->scene(),SIGNAL(selectionChanged()),this,SLOT(setViewSelect()));
    connect(view,SIGNAL(rubbingended()),this,SLOT(setViewSelect()));

    selectionTree = new SelectionTree(this);
    selectionTree->setEnabled(false);

    selectionTree->treeandCell = cellandTree;
    connect(selectionTree->moleculeTree,SIGNAL(itemChanged(QTreeWidgetItem*,int)),this,SLOT(TreeSelectionsUpdate(QTreeWidgetItem*)));

    connect(selectionTree->moleculeTree,SIGNAL(itemSelectionChanged()),this,SLOT(setCheck()));
    connect(selectionTree->moleculeTree,SIGNAL(showItemMenu()),this,SLOT(setItemcolor()));

    connect(selectionTree->criteriaselection,SIGNAL(currentIndexChanged(QString)),this,SLOT(selectCriteria()));
    connect(selectionTree->makeCriteria,SIGNAL(clicked()),this,SLOT(showCriteriamaker()));



    QSplitter *sdown = new QSplitter(Qt::Horizontal);
    sdown->addWidget(selectionTree);
    sdown->addWidget(view);
    sdown->setStretchFactor(1,1);

    QVBoxLayout *viewLayout = new QVBoxLayout;
    viewLayout->addWidget(sdown);

    QWidget *centrum = new QWidget(this);
    centrum->setLayout(viewLayout);
    setCentralWidget(centrum);

    addToolBar(toolbar);
    //selectionTree->hide();


}



void Voronoiview::FillFirst()
{
    cellandTree->clear();

  //  QHash<int,Atom>::iterator it;

    for(QHash<int,Atom>::iterator it = actuallayer->QHside.begin(); it != actuallayer->QHside.end();it++)
        {

       // if(!( it.value().prot  && it.value().getNumber() < 100000))
        {
        VT nvt;
        nvt.atom = &it.value();
        nvt.cell = new Vcell(view->linecolor,view->selectcolor,view->bgcolor,&(it.value()));
        // Atom *atom1 = &it.value();
        // Vcell *mcell = new Vcell(view->linecolor,view->selectcolor,view->bgcolor,&(it.value()));
         nvt.cell->setFlags(QGraphicsItem::ItemIsSelectable);
         nvt.cell->setData(0,(it->getNumber()));
         nvt.cell->setData(1,view->bgcolor);
         nvt.cell->setData(2,(it->getResname()));

          cellandTree->communicator.insert(it->getNumber(),nvt);
         // cellandTree->insertAtom(atom1);
        // contenthash[it->getNumber()] = mcell;
                   //  numbers.push_back(it->getNumber());


                     QString itemname = (((it->getResname())));
                     for (int i =0 ; i < selectionTree->toplist.size(); i++)
                     {
                         QString mname = selectionTree->toplist[i]->data(0,0).toString();

                         if(mname == itemname)
                        {
                        nvt.item = new QTreeWidgetItem;
                          nvt.item->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);

                          nvt.item->setText(0,itemname);
                          nvt.item->setData(1,0,it->getNumber());
                          nvt.item->setData(2,0,it->getResNumber());
                          nvt.item->setData(3,0,it->getArea());
                          nvt.item->setData(4,0,it->getNeighbors());
                          nvt.item->setData(5,0,it->getThick());
                          selectionTree->toplist[i]->addChild(nvt.item);
                          //cellandTree->insertTreeItem(item);
                         // selectionTree->childlist[it->getNumber()]=item;

                              break;
                       }


                }
                     QColor rcolor = Qt::white;
                     for(int ix = 0; ix < RCList.size(); ix++)
                        {

                            QString d = RCList[ix].first;
                            std::string c = d.toStdString();
                            std::string str((it.value().getResname().toStdString()));


                            if(c.compare(str)==0)
                            {
                                rcolor = (RCList[ix].second);
                                break;
                            }
                        }
                     nvt.CalcColors(
                                 rcolor,
                                 globalmaxarea,
                                 globalminarea,
                                 maxarea,
                                 minarea,
                                 globalmaxthick,
                                 globalminthick,
                                 maxthick,
                                 minthick,
                                 useglobalminarea,
                                 useglobalmaxarea,
                                 useglobalminthick,
                                 useglobalmaxthick);
                     cellandTree->communicator.insert(it->getNumber(),nvt);
                     //Mirror the voronoi diagram along the y-axis.
                     //nvt.cell->setTransform(QTransform().scale(1, -1));
                     view->scene()->addItem(nvt.cell);


    }
    }

    QRectF ff = view->scene()->sceneRect();
    view->scene()->setSceneRect(ff);
    //view->numbers = contenthash.keys();
  //  view->showLeg();
    selectionTree->setEnabled(true);
     view->setEnabled(true);

}

void Voronoiview::UpdateView()
{
   int coloringMethod = coloringmethod->currentIndex();
     QHash<int,VT>::iterator it;
     for(it = cellandTree->communicator.begin(); it != cellandTree->communicator.end(); it++)
     {    VT *nvt = &it.value();
         // Vcell *mcell = it->cell;
          //Atom atom = *it->atom;
          nvt->cell->pencolor= view->linecolor;
          nvt->cell->brushcolor = view->selectcolor;

          nvt->cell->setData(1,view->bgcolor);
          //Atom *a = &(*scenes[actualframenum])[newnumbers[i]];

              QColor rcolor;


                   for(int ix = 0; ix < RCList.size(); ix++)
                      {

                          QString d = RCList[ix].first;
                          std::string c = d.toStdString();
                          std::string str((nvt->atom->getResname().toStdString()));


                          if(c.compare(str)==0)
                          {
                              rcolor = (RCList[ix].second);
                              break;
                          }
                      }
                   nvt->CalcColors(
                               rcolor,
                               globalmaxarea,
                               globalminarea,
                               maxarea,
                               minarea,
                               globalmaxthick,
                               globalminthick,
                               maxthick,
                               minthick,
                               useglobalminarea,
                               useglobalmaxarea,
                               useglobalminthick,
                               useglobalmaxthick);

                   view->SetColors(
                               globalmaxarea,
                               globalminarea,
                               maxarea,
                               minarea,
                               globalmaxthick,
                               globalminthick,
                               maxthick,
                               minthick,
                               useglobalminarea,
                               useglobalmaxarea,
                               useglobalminthick,
                               useglobalmaxthick);

          if(coloringMethod == 1)//residue
             {

              nvt->cell->setData(1,nvt->Residuecolor);

             }

                  if(coloringMethod == 2)//area
                  {


                       nvt->cell->setData(1,nvt->Areacolor);

                  }
                  if(coloringMethod == 3  && !nvt->cell->isSelected())//neighbours
                      {

                                  nvt->cell->setData(1,nvt->NcColor);

                        }
                          if(coloringMethod == 4)//thickness
                          {
                             nvt->cell->setData(1,nvt->Thickcolor);

                          }


      nvt->cell->changedat(nvt->atom);


     }

     selectCriteria();
     showlegend();

}

void Voronoiview::UpdateTreeandView()
{
    view->scene()->blockSignals(true);
    selectionTree->moleculeTree->blockSignals(true);
     int coloringMethod = coloringmethod->currentIndex();

     QList<int>atomlistkeys = actuallayer->QHside.keys();

     QList<int> oldnumbers = cellandTree->communicator.keys();
     for (int j = 0 ; j < oldnumbers.size(); j++)
     {
         if(!atomlistkeys.contains(oldnumbers[j]))
         {
             view->scene()->removeItem(cellandTree->communicator[oldnumbers[j]].cell);
             delete cellandTree->communicator.find(oldnumbers[j]).value().cell;
             QTreeWidgetItem *item = cellandTree->communicator[oldnumbers[j]].item;
             QTreeWidgetItem *parent = item->parent();
             parent->removeChild(item);
             //delete(item);
             //delete cellandTree->communicator.find(oldnumbers[j]).value().cell;
             delete cellandTree->communicator.find(oldnumbers[j]).value().item;
             cellandTree->deleteEntry(oldnumbers[j]);

         }

     }

    for (int i = 0; i < atomlistkeys.size(); i++)
    {
        //if(!(actuallayer->QHside.find(atomlistkeys[i]).value().prot && actuallayer->QHside.find(atomlistkeys[i]).value().getNumber() < 100000))
        {
        VT nvt;


      //  qDebug()<< actuallayer->QHside.find(atomlistkeys[i]).value().getResname();

        if(cellandTree->communicator.find(atomlistkeys[i]) != cellandTree->communicator.end())
        {

            nvt = cellandTree->communicator.find(atomlistkeys[i]).value();
            nvt.atom = &actuallayer->QHside.find(atomlistkeys[i]).value();
            nvt.item->setData(2,0,nvt.atom->getResNumber());
            nvt.item->setData(3,0,nvt.atom->getArea());
            nvt.item->setData(4,0,nvt.atom->getNeighbors());
            nvt.item->setData(5,0,nvt.atom->getThick());
        }
       else
           {

             nvt.atom = &actuallayer->QHside.find(atomlistkeys[i]).value();

            // qDebug()<<actuallayer->QHside.find(atomlistkeys[i]).value().getResname();
             //qDebug()<<actuallayer->QHside.find(atomlistkeys[i]).value().getNumber();
            /*Create CELL */
            nvt.cell = new Vcell(view->linecolor,view->selectcolor,view->bgcolor,nvt.atom);
            nvt.cell->setFlags(QGraphicsItem::ItemIsSelectable);
            nvt.cell->setData(0,atomlistkeys[i]);
            nvt.cell->setData(1,view->bgcolor);
            nvt.cell->setData(2,nvt.atom->getResname());

            //cellandTree->insertVCell(mcell);
            view->scene()->addItem( nvt.cell);
            /*Create ITEM*/



            QString itemname = nvt.atom->getResname();
            for (int jt =0 ; jt < selectionTree->toplist.size(); jt++)
            {
                QString mname = selectionTree->toplist[jt]->data(0,0).toString();

                if(mname.compare(itemname)==0)
               {
                 nvt.item = new QTreeWidgetItem;
                 nvt.item->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);

                 nvt.item->setText(0,itemname);
                 nvt.item->setData(1,0,atomlistkeys[i]);
                 nvt.item->setData(2,0,nvt.atom->getResNumber());
                 nvt.item->setData(3,0,nvt.atom->getArea());
                 nvt.item->setData(4,0,nvt.atom->getNeighbors());
                 nvt.item->setData(5,0,nvt.atom->getThick());
                 selectionTree->toplist[jt]->addChild(nvt.item);

                 if(selectionTree->toplist[jt]->checkState(1)==Qt::Checked)
                     {
                       nvt.item->setSelected(true);
                       nvt.cell->setSelected(true);
                      }

                // cellandTree->insertTreeItem(item);

                     break;
              }
            }






            /*ITEMEND*/
           }







        nvt.cell->pencolor= view->linecolor;
        nvt.cell->brushcolor = view->selectcolor;

        nvt.cell->setData(1,view->bgcolor);
        //Atom *a = &(*scenes[actualframenum])[newnumbers[i]];
        QColor rcolor;


             for(int ix = 0; ix < RCList.size(); ix++)
                {

                    QString d = RCList[ix].first;
                    std::string c = d.toStdString();
                    std::string str((nvt.atom->getResname().toStdString()));


                    if(c.compare(str)==0)
                    {
                        rcolor = (RCList[ix].second);
                        break;
                    }
                }
             nvt.CalcColors(
                         rcolor,
                         globalmaxarea,
                         globalminarea,
                         maxarea,
                         minarea,
                         globalmaxthick,
                         globalminthick,
                         maxthick,
                         minthick,
                         useglobalminarea,
                         useglobalmaxarea,
                         useglobalminthick,
                         useglobalmaxthick);

             view->SetColors(
                         globalmaxarea,
                         globalminarea,
                         maxarea,
                         minarea,
                         globalmaxthick,
                         globalminthick,
                         maxthick,
                         minthick,
                         useglobalminarea,
                         useglobalmaxarea,
                         useglobalminthick,
                         useglobalmaxthick);
             if(coloringMethod == 1)//residue
                {
                  nvt.cell->setData(1,nvt.Residuecolor);
             }

                if(coloringMethod == 2)//area
                {


                     nvt.cell->setData(1,nvt.Areacolor);

                    nvt.item->setBackground(0,nvt.Areacolor);
                    // cellandTree->communicator[atomlistkeys[i]].Calccolor = mycolor;

                    }
                    if(coloringMethod == 3  && !nvt.cell->isSelected())//neighbours
                    {
                         nvt.cell->setData(1,nvt.NcColor);


                    }
                    if(coloringMethod == 4)//thickness
                    {
                        nvt.cell->setData(1,nvt.Thickcolor);
                        //nvt.item->setBackground(0,cellandTree->communicator[atomlistkeys[i]].Thickcolor);

                    }



                    cellandTree->communicator.insert(nvt.atom->getNumber(),nvt);
    nvt.cell->changedat(nvt.atom);
    //selectionTree->moleculeTree->repaint();
  //  mcell->update();

    }
    }
selectCriteria();
    view->scene()->blockSignals(false);
    selectionTree->moleculeTree->blockSignals(false);
   showlegend();
}


void Voronoiview::setCheck()
{


    view->scene()->blockSignals(true);
    QHash<int,VT>::Iterator it;
    for(it = cellandTree->communicator.begin(); it != cellandTree->communicator.end(); it++)
    {
        if(it->item->isSelected())
        {
            it->cell->setSelected(true);
        }
        else
        {
          it->cell->setSelected(false);
        }
    }

    view->scene()->blockSignals(false);
}

void Voronoiview::TreeSelectionsUpdate(QTreeWidgetItem *item)
{
    selectionTree->moleculeTree->blockSignals(true);
    view->scene()->blockSignals(true);

    if(item->childCount()!=0)
      {
       if(item->checkState(1)==Qt::Checked )
         {
          for (int i = 0 ; i < item->childCount(); i++)
              {

               item->child(i)->setSelected(true);
               int num = item->child(i)->data(1,0).toInt();
               cellandTree->communicator[num].cell->setSelected(true);
                //view2->setselect(item->child(i)->data(1,0).toInt());
               }
          }
     else if(item->checkState(1)==Qt::Unchecked )
            {
             for (int i = 0 ; i < item->childCount(); i++)
                 {

                 item->child(i)->setSelected(false);
                 int num = item->child(i)->data(1,0).toInt();
                 cellandTree->communicator[num].cell->setSelected(false);
                 }
            }
    }

    selectionTree->moleculeTree->blockSignals(false);
    view->scene()->blockSignals(false);
}



void Voronoiview::setCellColorsByType()
{

    RCList.clear();


    QTreeWidgetItemIterator it(selectionTree->moleculeTree,QTreeWidgetItemIterator::NotSelectable);
        while (*it)
        {
            if((*it)->parent()&&(selectionTree->moleculeTree->residues.contains((*it)->parent()->text(0))||(*it)->parent()->text(0).compare("Lipids")==0 ||(*it)->parent()->text(0).compare("Proteins")==0))
            {
                QString aa =  (*it)->text(0);
                QBrush ff = (*it)->background(0);
                QColor col = ff.color();
            RCList.push_back(qMakePair(aa,col));
            }
            ++it;
        }


}

void Voronoiview::setViewSelect()
{
    selectionTree->criteriaselection->setCurrentIndex(0);
    view->scene()->blockSignals(true);


   view->scene()->blockSignals(true);
   selectionTree->moleculeTree->blockSignals(true);

   QList<QGraphicsItem*>items = view->scene()->items();
   int x = items.size();
    for(int i = 0; i< x; i++)
    {

         int cell = items[i]->data(0).toInt();
        // QTreeWidgetItem *itemx = cellandTree->communicator.find(cell);
         if(items[i]->isSelected())
         {
             if(cellandTree->communicator.find(cell)!=cellandTree->communicator.end())
             {
                 cellandTree->communicator.find(cell)->selected = true;
                cellandTree->communicator.find(cell)->item->setSelected(true);
             }

         }
         else if(items[i]->isSelected()==false)
         {
             if(cellandTree->communicator.find(cell)!=cellandTree->communicator.end())
             {
                cellandTree->communicator.find(cell)->selected = false;
                cellandTree->communicator.find(cell)->item->setSelected(false);

             }
         }


            }


   view->scene()->blockSignals(false);
   selectionTree->moleculeTree->blockSignals(false);
}


void Voronoiview::getSelectedNumbers(QList<int> &nums)
{
    getTreeSelections();
    nums = numbers;
}

void Voronoiview::getTreeSelections()
{
    numbers.clear();
    //Downsidenumbers.clear();

    QTreeWidgetItemIterator it(selectionTree->moleculeTree);

    while(*it)
    {
        if((*it)->childCount() ==0 &&(*it)->isSelected())
        {
         int molnumber = (*it)->data(1,0).toInt();
         numbers.push_back(molnumber);
         }
        it++;
    }
     qSort(numbers);
}

void Voronoiview::setValues(double _maxarea,
                            double _minarea,
                            double _globalmaxarea,
                            double _globalminarea,
                            double _maxthick,
                            double _minthick,
                            double _globalmaxthick,
                            double _globalminthick)
{
   maxarea = _maxarea;
   minarea = _minarea;
   globalminarea = _globalminarea;

   globalmaxarea = _globalmaxarea;
  minthick = _minthick;
  globalminthick = _globalminthick;
   maxthick =_maxthick;
   globalmaxthick = _globalmaxthick;
}

void Voronoiview::closeEvent(QCloseEvent *event)
{
    emit closing();
    event->accept();
}
void Voronoiview::exportImage()
{
 QString fp = QDir::homePath();
// fileName += "/";
// fileName += "image";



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

 QString   fileName = QFileDialog::getSaveFileName(
        this, tr("Image File Name"), fp,
        filter.join(";;"));


    if ( !fileName.isEmpty() )
    {
        QFileInfo fi(fileName);
        QString ext = fi.suffix();
        const char* myChar = ext.toStdString().c_str();

         view->scene()->setSceneRect(view->scene()->itemsBoundingRect());
        QSize size = view->rect().size();
        size.scale(2592,1944,Qt::KeepAspectRatio);

        QImage img2(size,QImage::Format_ARGB32);
        QPainter p2(&img2);
        p2.setRenderHint(QPainter::Antialiasing);

     //view->scene()->render(&p2);
        view->render(&p2);
        p2.end();
         QImage img3 = img2;//.scaled(2592,1944,Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
         int dpm = int(600.0 / 0.0254); // ~600 DPI
         img3.setDotsPerMeterX(dpm);
         img3.setDotsPerMeterY(dpm);

       // QImage img3 =  img2.mirrored(false,true);


       img3.save(fileName,myChar);

    }



}
void Voronoiview::setColors()
{
   // vp = new viewPreferences(*view,coloringmethod->currentIndex(),this);
    vp->coloringmethod = coloringmethod->currentIndex();
    vp->setWindowFlags(Qt::Window);
    vp->show();
}
void Voronoiview::setcoloringMethod()
{

    if(vp->isVisible())
        vp->coloringmethod = coloringmethod->currentIndex();

   if(coloringmethod->currentIndex() == 0)
   {

      UpdateView();
      selectionTree->setColors(coloringmethod->currentIndex());

    }

       if(coloringmethod->currentIndex() == 1)//residue
       {
           setCellColorsByType();


       UpdateView();
       selectionTree->setColors(coloringmethod->currentIndex());


       }



          if(coloringmethod->currentIndex() == 2)//area
           {
          // view->ACList.clear();
           UpdateView();
          selectionTree->setColors(coloringmethod->currentIndex());

           }



              if(coloringmethod->currentIndex() == 3)//neighbours
               {
                   UpdateView();
                   selectionTree->setColors(coloringmethod->currentIndex());



               }
                  if(coloringmethod->currentIndex() == 4)//thickness
                   {
                     //view->DCList.clear();

                    UpdateView();
                    selectionTree->setColors(coloringmethod->currentIndex());

                   }
                 selectionTree->moleculeTree->blockSignals(false);

}

void Voronoiview::toggleGrid()
{
    bool checked =gridsel->isChecked();
    view->gridsel=checked;

    view->showgrid();

}

void Voronoiview::setItemcolor()
{
   coloringmethod->blockSignals(true);

   coloringmethod->setCurrentIndex(1);
   //setCellColorsByType();
    setcoloringMethod();
    coloringmethod->blockSignals(false);

}

void Voronoiview::settingglobals(int minareabool,int maxareabool,int minthickbool,int maxthickbool )
  {
      useglobalminarea = minareabool;
       useglobalmaxarea= maxareabool;
      useglobalminthick = minthickbool;
      useglobalmaxthick = maxthickbool;
      needrecolor = 1;
  }

void Voronoiview::showlegend()
  {

    bool checked =drawleg->isChecked();
    view->legendselect=checked;
    if(coloringmethod->currentIndex() < 2)
        view->legendselect=false;

    view->showlegend(coloringmethod->currentIndex());
}






void Voronoiview::selectCriteria()
{
    Critall actualcrit;
    QString text = selectionTree->criteriaselection->currentText();
    if(text.compare("No criteria") != 0)
    {
    if(criterias->find(text)!=criterias->end())
    {
        actualcrit=criterias->find(text).value();
        SelectmatchCriterion_List(actualcrit.critlist,actualcrit.and_or);
    }
}
}

void Voronoiview::SelectmatchCriterion_List(QList<Criterion> critlist, bool and_or)
 {
    view->scene()->blockSignals(true);
    selectionTree->moleculeTree->blockSignals(true);

             for(QHash<int,VT> ::iterator it = cellandTree->communicator.begin(), end = cellandTree->communicator.end(); it != end; it++)
             {
                 if(and_or)
                 {
                     if( it.value().atom->matchCriterion_list_all(critlist))
                          {
                         it.value().cell->setSelected(true);
                         it.value().item->setSelected(true);

                          }
                     else
                     {
                         it.value().cell->setSelected(false);
                         it.value().item->setSelected(false);

                     }
                 }
                 else
                 {

                     if(it.value().atom->matchCriterion_list_single(critlist))
                     {
                    it.value().cell->setSelected(true);
                    it.value().item->setSelected(true);

                     }
                     else
                     {
                         it.value().cell->setSelected(false);
                         it.value().item->setSelected(false);

                     }
                  }

             }
             view->scene()->blockSignals(false);
             selectionTree->moleculeTree->blockSignals(false);
            // UpdateView();

 }

void Voronoiview::showCriteriamaker()
{
    critmaker = new CriterionWidget(selectionTree->residues,*criterias);
    connect(critmaker,SIGNAL(criteriacreated(QString)),this,SLOT(addCriteria(QString)));
    QString name("Criterion ");
    int num = selectionTree->criteriaselection->count();
   QString numstr;
   numstr.setNum(num);
   name += numstr;
    critmaker->criterionName->setText(name);
    critmaker->show();


}

void Voronoiview::addCriteria(QString a)
{
    QStringList allitems;
    for(int i = 0 ; i < selectionTree->criteriaselection->count(); i++)
    {
        allitems.append(selectionTree->criteriaselection->itemText(i));
    }
    if(!allitems.contains(a))
        selectionTree->criteriaselection->addItem(a);

    emit critcreate(side);// QList comboitems = selectionTree->criteriaselection->
}


void Voronoiview::exportDat()
{
    QStringList allitems;
    for(int i = 0 ; i < selectionTree->criteriaselection->count(); i++)
    {
        allitems.append(selectionTree->criteriaselection->itemText(i));
    }
    getTreeSelections();
    exportingwidget->populate(&allitems,vcore->framemembrans.size(),currentframe,criterias,&numbers,vcore,side);
    exportingwidget->show();
/*
    QString fp = QDir::homePath();
   // fp += "/Frame.txt";
   int allframes = 0;


    QStringList filter;
    filter += "Txt Documents (*.txt)";
    filter += "XML Documents (*.xml)";
    if(vcore->framemembrans.size() > 1){
    QMessageBox msgBox(this);
    msgBox.setText("You can export the current frame or all frames.");
    msgBox.setInformativeText("Do you want to export all frames?");
    msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
    msgBox.setDefaultButton(QMessageBox::No);
    int ret = msgBox.exec();
    switch (ret) {
      case QMessageBox::Yes:
        allframes=1;
          break;
      case QMessageBox::No:
        allframes=0;
          break;
      default:
          // should never be reached
          break;
    }
    }



   QString fileName = QFileDialog::getSaveFileName(
        this, "Export File Name", fp,
        filter.join(";;"));
             if ( !fileName.isEmpty())
             {
                 QFileInfo ff (fileName);
                 QString suff = ff.suffix();
                 if(suff == "txt")
                 {
                     QFile file(fileName);
                     if (!file.open(QFile::WriteOnly | QFile::Text))
                     {
                             QMessageBox::warning(this, tr("VLayers"),
                                                  tr("Cannot write file %1:\n%2.")
                                                  .arg(fileName)
                                                  .arg(file.errorString()));
                             return;
                     }
                     else
                     {   QHash<int,Atom>::iterator it;
                         QTextStream out(&file);
                          out <<"#VLayers"<<"\n";
                         out << "#Number"<<"  "<<"Name"<<"  "<<"Residue"<<"  "<<"ResidueID"<<"  "<<"X"<<"  "<<"Y"<<"  "<<"Z"<<"  "<<"Time"<<"  "<<"Area"<<"  "<<"Thick"<<"\n";
                         if(allframes == 1)
                         {
                         for(int l = 0; l < vcore->framemembrans.size();l++)
                         {
                             out <<"#Framenumber"<<" "<<l<<"\n";

                             if(side == 0)//upside
                             {
                              for(it = vcore->framemembrans[l].upside->QHside.begin(); it != vcore->framemembrans[l].upside->QHside.end(); it++)
                                {
                                 out <<it.value().getNumber()<<"  "<<it.value().getName()<<"  "<<it.value().getResname()<<"  "<<it.value().getResNumber()<<"  "<<it.value().getX()/10.0<<"  "<<it.value().getY()/10.0<<"  "<<it.value().getZ()/10.0<<"  "<<it.value().getTime()<<"  "<<it.value().getArea()<<"  "<<it.value().getThick()<<"\n";
                                }
                             }

                             if(side == 1)//downside
                             {
                              for(it = vcore->framemembrans[l].downside->QHside.begin(); it != vcore->framemembrans[l].downside->QHside.end(); it++)
                                 {
                                 out <<it.value().getNumber()<<"  "<<it.value().getName()<<"  "<<it.value().getResname()<<"  "<<it.value().getResNumber()<<"  "<<it.value().getX()/10.0<<"  "<<it.value().getY()/10.0<<"  "<<it.value().getZ()/10.0<<"  "<<it.value().getTime()<<"  "<<it.value().getArea()<<"  "<<it.value().getThick()<<"\n";
                                 }
                             }

                         }

                         }
                         if(allframes == 0)
                         {
                         for(it = actuallayer->QHside.begin(); it != actuallayer->QHside.end(); it++)
                         {
                             out <<it.value().getNumber()<<"  "<<it.value().getName()<<"  "<<it.value().getResname()<<"  "<<it.value().getResNumber()<<"  "<<it.value().getX()/10.0<<"  "<<it.value().getY()/10.0<<"  "<<it.value().getZ()/10.0<<"  "<<it.value().getTime()<<"  "<<it.value().getArea()<<"  "<<it.value().getThick()<<"\n";
                         }
                         }
                     }
                 }
                 if(suff == "xml")
                 {
                     QFile file(fileName);
                     if (!file.open(QFile::WriteOnly | QFile::Text))
                     {
                             QMessageBox::warning(this, tr("VLayers"),
                                                  tr("Cannot write file %1:\n%2.")
                                                  .arg(fileName)
                                                  .arg(file.errorString()));
                             return;
                     }
                     writeSaveXML *writer = new writeSaveXML(actuallayer);
                     writer->writeFile(&file);
                 }
                 if(suff != "xml" && suff != "txt")
                 {

                     QMessageBox::warning(this, tr("VLayers"),
                                          tr("No suffix (.xm/.txt) found for file %1:\n.")
                                          .arg(fileName));
                     return;

                 }
             }
             */
}
