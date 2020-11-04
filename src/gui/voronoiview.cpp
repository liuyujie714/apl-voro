#include "voronoiview.h"


Voronoiview::Voronoiview(unsigned int memID,
                         unsigned int view_id,
                         QHash<unsigned int, core*> *cores,
                         QString window_title,
                         int controller_frame,
                         int max_frame,
                         QWidget *parent)
    : QDockWidget(parent)
{
    this->memID = memID;
    view_id_ = view_id;
    useglobalminthick = true;
    useglobalmaxthick = true;
    useglobalminarea  = true;
    useglobalmaxarea  = true;
    needrecolor = false;
    side = 0;
    criterias = new QHash<QString, Critall>;

    vcores = cores;
    active_leaflet_ = "upside";

    setWindowTitle(window_title + " " + QString::number(view_id));

    setContextMenuPolicy(Qt::NoContextMenu);
    cellandTree = new TreeCellModell;
    view = new graphViewer(this);
    view->setEnabled(false);
    view->treeCell = cellandTree;

    QToolBar *toolbar = new QToolBar(this);

    QToolButton *colorbutton = new QToolButton();
    colorbutton->setObjectName(QString::fromUtf8("Color"));
    colorbutton->setIcon(QIcon(QPixmap(":img/ColorOption.png")));
    colorbutton->setText("Color");
    colorbutton->setEnabled(true);
    colorbutton->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

    QToolButton *imgexport = new QToolButton();
    imgexport->setObjectName(QString::fromUtf8("Image"));
    imgexport->setIcon(QIcon(QPixmap(":img/imagexport.png")));
    imgexport->setText("Image");
    imgexport->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    imgexport->setEnabled(true);

    gridsel = new QToolButton();
    gridsel->setObjectName(QString::fromUtf8("Grid"));
    gridsel->setIcon(QIcon(QPixmap(":img/raster.png")));
    gridsel->setText("Grid");
    gridsel->setCheckable(true);
    gridsel->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    gridsel->setEnabled(true);
    gridsel->setAutoRaise(true);

    drawleg = new QToolButton();
    drawleg->setObjectName(QString::fromUtf8("LEGEND"));
    drawleg->setIcon(QIcon(QPixmap(":img/legende.png")));
    drawleg->setText("Legend");
    drawleg->setCheckable(true);
    drawleg->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    drawleg->setEnabled(true);

    QToolButton *exportFile = new QToolButton();
    exportFile->setObjectName(QString::fromUtf8("XML/TXT"));
    exportFile->setIcon(QIcon(QPixmap(":img/xmltxt.png")));
    exportFile->setText("XML/TXT");
    exportFile->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    exportFile->setEnabled(true);

    QLabel *coloringlabel = new QLabel(toolbar);
    coloringlabel->setText("Coloring Method:");

    QStringList methods;
    methods.push_back("None");
    methods.push_back("by Residue");
    methods.push_back("by Area");
    methods.push_back("by Neighbors");
    methods.push_back("by Thickness");

    coloringmethod = new QComboBox(toolbar);
    coloringmethod->insertItems(0,methods);
    coloringmethod->setEnabled(true);

    leaflet_selection = new QComboBox(toolbar);
    leaflet_selection->insertItems(0, (*vcores)[memID]->get_leaflet_names());
    leaflet_selection->setEnabled(true);

    toolbar->addWidget(coloringlabel);
    toolbar->addWidget(coloringmethod);
    toolbar->addWidget(imgexport);
    toolbar->addWidget(colorbutton);
    toolbar->addWidget(gridsel);
    toolbar->addWidget(drawleg);
    toolbar->addWidget(exportFile);
    toolbar->addWidget(leaflet_selection);

    vp = new viewPreferences(*view,coloringmethod->currentIndex(),this);
    vp->setVisible(false);

    selectionTree = new SelectionTree(this);
    selectionTree->setEnabled(false);
    selectionTree->treeandCell = cellandTree;
    selectionTree->makeParents(&(*vcores)[memID]->lipids["upside"], &(*vcores)[memID]->peptidenames);

    QSplitter *sdown = new QSplitter(Qt::Horizontal);
    sdown->addWidget(selectionTree);
    sdown->addWidget(view);
    sdown->setStretchFactor(1, 1);

    QVBoxLayout *viewLayout = new QVBoxLayout;
    viewLayout->addWidget(sdown);

    QMainWindow *voro_widget = new QMainWindow(parent);
    voro_widget->setCentralWidget(sdown);
    voro_widget->addToolBar(toolbar);
    setWidget(voro_widget);

    connect(colorbutton, SIGNAL(clicked()), this, SLOT(setColors()));
    connect(imgexport, SIGNAL(clicked()),this ,SLOT(exportImage()));
    connect(exportFile, SIGNAL(clicked()), SLOT(exportDat()));
    connect(gridsel, SIGNAL(toggled(bool)), SLOT(toggleGrid()));
    connect(drawleg, SIGNAL(toggled(bool)), SLOT(showlegend()));
    connect(coloringmethod, SIGNAL(currentIndexChanged(int)), this, SLOT(setcoloringMethod()));
    connect(leaflet_selection, SIGNAL(currentIndexChanged(int)), this, SLOT(set_leaflet()));
    connect(vp, SIGNAL(needredraw(int)), this, SLOT(UpdateView()));
    connect(vp, SIGNAL(setglobals(int, int, int, int)), this, SLOT(settingglobals(int, int, int, int)));
    connect(view->scene(), SIGNAL(selectionChanged()), this, SLOT(setViewSelect()));
    connect(view, SIGNAL(rubbingended()), this, SLOT(setViewSelect()));
    connect(selectionTree->moleculeTree, SIGNAL(itemChanged(QTreeWidgetItem*, int)), this, SLOT(TreeSelectionsUpdate(QTreeWidgetItem*)));
    connect(selectionTree->moleculeTree, SIGNAL(itemSelectionChanged()), this, SLOT(setCheck()));
    connect(selectionTree->moleculeTree, SIGNAL(showItemMenu()),this, SLOT(setItemcolor()));
    connect(selectionTree->criteriaselection, SIGNAL(currentIndexChanged(QString)), this, SLOT(selectCriteria()));
    connect(selectionTree->makeCriteria, SIGNAL(clicked()), this, SLOT(showCriteriamaker()));

    update(controller_frame, max_frame);
    FillFirst();
    show();
}


void Voronoiview::update(int controller_frame, int max_frame)
{
    int frame = 0;
    unsigned int *sync_frames = (*vcores)[memID]->get_sync_frames();
    if (max_frame != 0)
    {
        frame = (int(sync_frames[0]) + controller_frame * int(sync_frames[1] - sync_frames[0]) / max_frame);
    }
    view->actualframenum = frame;
    currentframe = frame;
    UpdateTreeandView();
}


void Voronoiview::FillFirst()
{
    QRectF ff = view->scene()->sceneRect();
    view->scene()->setSceneRect(ff);
    selectionTree->setEnabled(true);
    view->setEnabled(true);
}


void Voronoiview::UpdateView()
{
    int coloringMethod = coloringmethod->currentIndex();
    QHash<int,VT>::iterator it;
    for(it = cellandTree->communicator.begin(); it != cellandTree->communicator.end(); it++)
    {
        VT *nvt = &it.value();
        nvt->cell->pencolor= view->linecolor;
        nvt->cell->brushcolor = view->selectcolor;

        nvt->cell->setData(1, view->bgcolor);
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
        nvt->CalcColors(rcolor,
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

        view->SetColors(globalmaxarea,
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

        switch (coloringMethod) {
        case 1:
            nvt->cell->setData(1, nvt->Residuecolor);
            break;
        case 2:
            nvt->cell->setData(1, nvt->Areacolor);
            break;
        case 3:
            if (!nvt->cell->isSelected())
                nvt->cell->setData(1, nvt->NcColor);
            break;
        case 4:
            nvt->cell->setData(1, nvt->Thickcolor);
            break;
        }

        nvt->cell->changedat(nvt->atom);
     }

     selectCriteria();
     showlegend();
}


void Voronoiview::update_globals(double glob_min_thick, double glob_max_thick, double glob_min_area, double glob_max_area)
{
    /* Update global max and minvalues when a new membrane is loaded.
     */
    if (glob_min_thick < globalminthick)
        globalminthick = glob_min_thick;
    if (glob_max_thick > globalmaxthick)
        globalmaxthick = glob_max_thick;
    if (glob_min_area < globalminarea)
        globalminarea = glob_min_area;
    if (glob_max_area > globalmaxarea)
        globalmaxarea = glob_max_area;
}


void Voronoiview::UpdateTreeandView()
{
    view->scene()->blockSignals(true);
    selectionTree->moleculeTree->blockSignals(true);

    getTreeSelections();
    int actualframenum = view->actualframenum;

    QHashIterator <unsigned int, core*> vcore_iter(*vcores);

    double max_area, min_area, max_thick, min_thick, glob_max_area, glob_min_area, glob_max_thick, glob_min_thick;
    max_area = (*vcores)[memID]->framemembrans[actualframenum].leaflets[active_leaflet_]->Maxarea;
    min_area = (*vcores)[memID]->framemembrans[actualframenum].leaflets[active_leaflet_]->Minarea;
    max_thick = (*vcores)[memID]->framemembrans[actualframenum].leaflets[active_leaflet_]->Maxthick;
    min_thick = (*vcores)[memID]->framemembrans[actualframenum].leaflets[active_leaflet_]->Minthick;
    glob_max_area = (*vcores)[memID]->max_area[active_leaflet_];
    glob_min_area = (*vcores)[memID]->min_area[active_leaflet_];
    glob_max_thick = (*vcores)[memID]->max_thickness[active_leaflet_];
    glob_min_thick = (*vcores)[memID]->min_thickness[active_leaflet_];

    while (vcore_iter.hasNext())
    {
        vcore_iter.next();
        if (vcore_iter.value()->framemembrans[actualframenum].leaflets[active_leaflet_]->Maxarea > max_area)
            max_area = vcore_iter.value()->framemembrans[actualframenum].leaflets[active_leaflet_]->Maxarea;
        if (vcore_iter.value()->framemembrans[actualframenum].leaflets[active_leaflet_]->Minarea < min_area)
            min_area = vcore_iter.value()->framemembrans[actualframenum].leaflets[active_leaflet_]->Minarea;
        if (vcore_iter.value()->max_area[active_leaflet_] > glob_max_area)
            glob_max_area = vcore_iter.value()->max_area[active_leaflet_];
        if (vcore_iter.value()->min_area[active_leaflet_] < glob_min_area)
            glob_min_area = vcore_iter.value()->min_area[active_leaflet_];
        if (vcore_iter.value()->framemembrans[actualframenum].leaflets[active_leaflet_]->Maxthick > max_thick)
            max_thick = vcore_iter.value()->framemembrans[actualframenum].leaflets[active_leaflet_]->Maxthick;
        if (vcore_iter.value()->framemembrans[actualframenum].leaflets[active_leaflet_]->Minthick < min_thick)
            min_thick = vcore_iter.value()->framemembrans[actualframenum].leaflets[active_leaflet_]->Minthick;
        if (vcore_iter.value()->max_thickness[active_leaflet_] > glob_max_thick)
            glob_max_thick = vcore_iter.value()->max_thickness[active_leaflet_];
        if (vcore_iter.value()->min_thickness[active_leaflet_] < glob_min_thick)
            glob_min_thick = vcore_iter.value()->min_thickness[active_leaflet_];
    }

    setValues(max_area,
              min_area,
              glob_max_area,
              glob_min_area,
              max_thick,
              min_thick,
              glob_max_thick,
              glob_min_thick);

    actuallayer = (*vcores)[memID]->framemembrans[actualframenum].leaflets[active_leaflet_];

    int coloringMethod = coloringmethod->currentIndex();

    QList<int>atomlistkeys = actuallayer->QHside.keys();

    QList<int> oldnumbers = cellandTree->communicator.keys();
    for (int j = 0 ; j < oldnumbers.size(); j++)
    {
        // Remove lipids that will no longer be part of the layer
        if(!atomlistkeys.contains(oldnumbers[j]))
        {
            view->scene()->removeItem(cellandTree->communicator[oldnumbers[j]].cell);
            delete cellandTree->communicator.find(oldnumbers[j]).value().cell;
            QTreeWidgetItem *item = cellandTree->communicator[oldnumbers[j]].item;
            QTreeWidgetItem *parent = item->parent();
            if (parent != nullptr)
                parent->removeChild(item);
            delete cellandTree->communicator.find(oldnumbers[j]).value().item;
            cellandTree->deleteEntry(oldnumbers[j]);
        }
    }

    view->SetColors(globalmaxarea,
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

    for (int i = 0; i < atomlistkeys.size(); i++)
    {
        VT nvt;
        // Cell already exists. Just update cell.
        if(cellandTree->communicator.find(atomlistkeys[i]) != cellandTree->communicator.end())
        {
            nvt = cellandTree->communicator.find(atomlistkeys[i]).value();
            nvt.atom = &actuallayer->QHside.find(atomlistkeys[i]).value();

            nvt.item->setData(2, Qt::DisplayRole, nvt.atom->getResNumber());
            nvt.item->setData(3, Qt::DisplayRole, nvt.atom->getArea());
            nvt.item->setData(4, Qt::DisplayRole, nvt.atom->getNeighbors());
            nvt.item->setData(5, Qt::DisplayRole, nvt.atom->getThick());
        }
        else // Create new cell.
        {
            nvt.atom = &actuallayer->QHside.find(atomlistkeys[i]).value();

            /*Create CELL */
            nvt.cell = new Vcell(view->linecolor,view->selectcolor,view->bgcolor,nvt.atom);
            nvt.cell->setFlags(QGraphicsItem::ItemIsSelectable);
            nvt.cell->setData(0,atomlistkeys[i]);
            nvt.cell->setData(1,view->bgcolor);
            nvt.cell->setData(2,nvt.atom->getResname());

            view->scene()->addItem( nvt.cell);
            /*Create ITEM*/

            QString itemname = nvt.atom->getResname();

            nvt.item = new QTreeWidgetItem;
            nvt.item->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);

            nvt.item->setText(0, itemname);
            nvt.item->setData(1, 0, atomlistkeys[i]);
            nvt.item->setData(2, 0, nvt.atom->getResNumber());
            nvt.item->setData(3, 0, nvt.atom->getArea());
            nvt.item->setData(4, 0, nvt.atom->getNeighbors());
            nvt.item->setData(5, 0, nvt.atom->getThick());

            for (int jt =0 ; jt < selectionTree->toplist.size(); jt++)
            {
                QString mname = selectionTree->toplist[jt]->data(0,0).toString();

                if(mname.compare(itemname)==0)
                {

                    selectionTree->toplist[jt]->addChild(nvt.item);

                    if(selectionTree->toplist[jt]->checkState(1)==Qt::Checked)
                    {
                        nvt.item->setSelected(true);
                        nvt.cell->setSelected(true);
                    }
                    break;
                }
            }
        }

        nvt.cell->pencolor= view->linecolor;
        nvt.cell->brushcolor = view->selectcolor;

        nvt.cell->setData(1,view->bgcolor);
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
        nvt.CalcColors(rcolor,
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

        switch (coloringMethod)
        {
        case 1: //residue
            nvt.cell->setData(1, nvt.Residuecolor);
            break;
        case 2: //area
            nvt.cell->setData(1, nvt.Areacolor);
            nvt.item->setBackground(0, nvt.Areacolor);
            break;
        case 3: //neighbours
            nvt.cell->setData(1, nvt.NcColor);
            break;
        case 4: //thickness
            nvt.cell->setData(1, nvt.Thickcolor);
            break;
        }

        cellandTree->communicator.insert(nvt.atom->getNumber(),nvt);
        nvt.cell->changedat(nvt.atom);
    }
    selectCriteria();
    view->scene()->blockSignals(false);
    selectionTree->moleculeTree->blockSignals(false);
    showlegend();
}


void Voronoiview::setCheck()
{
    view->scene()->blockSignals(true);
    for(QHash<int,VT>::Iterator it = cellandTree->communicator.begin();
        it != cellandTree->communicator.end(); it++)
    {
        if(it->item->isSelected())
            it->cell->setSelected(true);
        else
            it->cell->setSelected(false);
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

    QTreeWidgetItemIterator it(selectionTree->moleculeTree,
                               QTreeWidgetItemIterator::NotSelectable);
    while (*it)
    {
        if((*it)->parent()
                && (selectionTree->moleculeTree->residues.contains((*it)->parent()->text(0))
                    || (*it)->parent()->text(0).compare("Lipids")==0
                    ||(*it)->parent()->text(0).compare("Proteins")==0))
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
    selectionTree->moleculeTree->blockSignals(true);

    QList<QGraphicsItem*>items = view->scene()->items();
    int x = items.size();

    for(int i = 0; i< x; i++)
    {
        int cell = items[i]->data(0).toInt();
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
    emit selection_changed(view_id_);
}


void Voronoiview::getSelectedNumbers(QList<int> &nums)
{
    getTreeSelections();
    nums = numbers;
}


void Voronoiview::getTreeSelections()
{
    numbers.clear();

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
    const QList<QByteArray> imageFormats = QImageWriter::supportedImageFormats();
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
            QString up;
            up += imageFormats[i].toUpper();
            up += "(";
            imageFilter += ")";
            up += imageFilter;
            filter += up;
        }
    }

    QString fileName = QFileDialog::getSaveFileName(this,
                                                    tr("Image File Name"),
                                                    fp,
                                                    filter.join(";;"));

    if (!fileName.isEmpty())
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

        view->render(&p2);
        p2.end();
        QImage img3 = img2;
        int dpm = int(600.0 / 0.0254); // ~600 DPI
        img3.setDotsPerMeterX(dpm);
        img3.setDotsPerMeterY(dpm);
        img3.save(fileName,myChar);
    }
}


void Voronoiview::setColors()
{
    vp->coloringmethod = coloringmethod->currentIndex();
    vp->setWindowFlags(Qt::Window);
    vp->show();
}


void Voronoiview::setcoloringMethod()
{
    if(vp->isVisible())
        vp->coloringmethod = coloringmethod->currentIndex();

    if (coloringmethod->currentIndex() == 1)  // residue
        setCellColorsByType();

    UpdateView();
    selectionTree->setColors(coloringmethod->currentIndex());
    selectionTree->moleculeTree->blockSignals(false);
}


void Voronoiview::toggleGrid()
{
    bool checked = gridsel->isChecked();
    view->gridsel=checked;
    view->showgrid();
}


void Voronoiview::setItemcolor()
{
   coloringmethod->blockSignals(true);
   coloringmethod->setCurrentIndex(1);
   setcoloringMethod();
   coloringmethod->blockSignals(false);
}


void Voronoiview::settingglobals(int minareabool,
                                 int maxareabool,
                                 int minthickbool,
                                 int maxthickbool)
{
    useglobalminarea = !minareabool;
    useglobalmaxarea= !maxareabool;
    useglobalminthick = !minthickbool;
    useglobalmaxthick = !maxthickbool;
    needrecolor = 1;
}


void Voronoiview::showlegend()
{
    view->legendselect = drawleg->isChecked();
    if (coloringmethod->currentIndex() < 2)
        view->legendselect = false;

    view->show_legend(coloringmethod->currentIndex());
}


void Voronoiview::selectCriteria()
{
    Critall actualcrit;
    QString text = selectionTree->criteriaselection->currentText();
    if((text.compare("No criteria") != 0)
            && (criterias->find(text)!=criterias->end()))
    {
        actualcrit=criterias->find(text).value();
        SelectmatchCriterion_List(actualcrit.critlist,actualcrit.and_or);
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
}


void Voronoiview::showCriteriamaker()
{
    CriterionWidget *critmaker = new CriterionWidget(selectionTree->residues,*criterias);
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

    emit critcreate(side);
}


void Voronoiview::exportDat()
{
    QStringList allitems;
    for(int i = 0 ; i < selectionTree->criteriaselection->count(); i++)
    {
        allitems.append(selectionTree->criteriaselection->itemText(i));
    }
    getTreeSelections();
    FramePrinterWidget *exportingwidget = new FramePrinterWidget;
    exportingwidget->populate(&allitems,
                              (*vcores)[memID]->framemembrans.size(),
                              currentframe,
                              criterias,
                              &numbers,
                              (*vcores)[memID],
                              side);
    exportingwidget->show();
}


void Voronoiview::set_leaflet_names(QStringList leaflet_names)
{
    leaflet_selection->insertItems(0, leaflet_names);
    leaflet_selection->setEnabled(true);
}


void Voronoiview::set_leaflet()
{
    cellandTree->clear();
    active_leaflet_ = leaflet_selection->currentText();
    if (active_leaflet_ == "upside")
        side = 0;
    else
        side = 1;
    view->clear();
    selectionTree->clear();
    selectionTree->makeParents(&(*vcores)[memID]->lipids[active_leaflet_], &(*vcores)[memID]->peptidenames);
    UpdateTreeandView();
    view->showgrid();
}
