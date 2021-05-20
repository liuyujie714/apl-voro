#include "voronoidock.hpp"

VoronoiDock::VoronoiDock(unsigned int memID,
                         unsigned int view_id,
                         QHash<unsigned int, core*> *cores,
                         QString window_title,
                         int controller_frame,
                         int max_frame,
                         QWidget *parent)
    :QDockWidget(parent)
{
    // set variables
    this->memID = memID;
    view_id_ = view_id;
    needrecolor = false;
    side = 0;
    area_mode = 0;
    thickness_mode = 0;
    criterias = new QHash<QString, Critall>;
    vcores = cores;
    active_leaflet_ = "upside";
    simulation = (*cores)[memID];
    scale_factor = 1;
    maxarea = 3;
    minarea = 0;
    maxthick = 5;
    minthick = 0;
    currentframe = 0;

    linecolor = Qt::black;
    selectcolor = Qt::blue;
    bgcolor = Qt::white;

    // UI
    setWindowTitle(window_title + " " + QString::number(view_id));
    setContextMenuPolicy(Qt::NoContextMenu);
    cellandTree = new TreeCellModell;

    lipid_properties = new QTreeWidget();
    QStringList property_headers;
    property_headers << "Types" << "Atomnumber" << "Residuenumber" << "Area (nm²)" << "Neighb."
                     << "Thick (nm)" << "Key Atom" << "X" << "Y" << "Z";
    lipid_properties->setHeaderLabels(property_headers);
    makeParents(&(*vcores)[memID]->lipids["upside"], &(*vcores)[memID]->peptidenames);
    voronoi_view = new VoronoiGraphicsView(this);

    // Selection tool, lipid properties and averages
    criteriaselection = new QComboBox;
    criteriaselection->addItem("No criteria");
    makeCriteria = new QPushButton;
    makeCriteria->setText("New selection model");
    QHBoxLayout *criterialayout = new QHBoxLayout;
    criterialayout->addWidget(criteriaselection);
    criterialayout->addWidget(makeCriteria);
    QVBoxLayout *treerun = new QVBoxLayout;
    treerun->addLayout(criterialayout);
    treerun->addWidget(lipid_properties);
    averages_table = new QTableWidget(this);
    averages_table->setRowCount(3);
    averages_table->setColumnCount(5);
    averages_table->setItem(0, 1, new QTableWidgetItem("Avg. Area"));
    averages_table->setItem(0, 2, new QTableWidgetItem("Std. deviation"));
    averages_table->setItem(0, 3, new QTableWidgetItem("Avg. Thickness"));
    averages_table->setItem(0, 4, new QTableWidgetItem("Std. deviation"));
    averages_table->setItem(1, 0, new QTableWidgetItem("total"));
    averages_table->setItem(2, 0, new QTableWidgetItem("selection"));
    treerun->addWidget(averages_table);
    QWidget *selection_tool = new QWidget(this);
    selection_tool->setLayout(treerun);

    QSplitter *sdown = new QSplitter(Qt::Horizontal);
    sdown->addWidget(selection_tool);
    sdown->addWidget(voronoi_view);
    sdown->setStretchFactor(1, 1);

    QVBoxLayout *viewLayout = new QVBoxLayout;
    viewLayout->addWidget(sdown);

    QMainWindow *voro_widget = new QMainWindow(parent);
    voro_widget->setCentralWidget(sdown);
    setWidget(voro_widget);

    connect(lipid_properties, SIGNAL(itemChanged(QTreeWidgetItem*, int)), this, SLOT(TreeSelectionsUpdate(QTreeWidgetItem*)));

    update(controller_frame, max_frame);
    show();
}


void VoronoiDock::update_globals()
{
    /* Update global max and minvalues when a new membrane is loaded.
     */

    globalminarea = 1000000;
    globalmaxarea = 0;
    globalminthick = 1000000;
    globalmaxthick = 0;

    if (area_mode == 0)
    {
        QList<unsigned int> core_keys = vcores->keys();
        for (int i = 0; i < core_keys.length(); i++)
        {
            globalminarea = min(globalminarea, (*vcores)[core_keys[i]]->min_area[active_leaflet_]);
            globalmaxarea = max(globalmaxarea, (*vcores)[core_keys[i]]->max_area[active_leaflet_]);
        }
    }
    else if (area_mode == 1)
    {
        globalminarea = (*vcores)[memID]->framemembrans[currentframe].leaflets[active_leaflet_]->Minarea;
        globalmaxarea = (*vcores)[memID]->framemembrans[currentframe].leaflets[active_leaflet_]->Maxarea;
    }
    else
        vp->custom_area_margins(globalminarea, globalmaxarea);

    if (thickness_mode == 0)
    {
        QList<unsigned int> core_keys = vcores->keys();
        for (int i = 0; i < core_keys.length(); i++)
        {
            globalminthick = min(globalminthick, (*vcores)[core_keys[i]]->min_thickness[active_leaflet_]);
            globalmaxthick = max(globalmaxthick, (*vcores)[core_keys[i]]->max_thickness[active_leaflet_]);
        }
    }
    else if (thickness_mode == 1)
    {
        globalminthick = (*vcores)[memID]->framemembrans[currentframe].leaflets[active_leaflet_]->Minthick;
        globalmaxthick = (*vcores)[memID]->framemembrans[currentframe].leaflets[active_leaflet_]->Maxthick;
    }
    else
        vp->custom_thickness_margins(globalminthick, globalmaxthick);
}


void VoronoiDock::get_tree_selections()
{
    numbers.clear();

    QTreeWidgetItemIterator it(lipid_properties);

    while(*it)
    {
        if((*it)->childCount() == 0 && (*it)->isSelected())
        {
            int molnumber = (*it)->data(1,0).toInt();
            numbers.push_back(molnumber);
        }
        it++;
    }
    qSort(numbers);
}


void VoronoiDock::selectCriteria()
{
    Critall actualcrit;
    QString text = criteriaselection->currentText();
    if((text.compare("No criteria") != 0)
            && (criterias->find(text)!=criterias->end()))
    {
        actualcrit=criterias->find(text).value();
        SelectmatchCriterion_List(actualcrit.critlist,actualcrit.and_or);
    }
}


void VoronoiDock::update_info(QString name, double time, int frame, double avg_apl, double avg_thickness)
{
//    QString voro_info = QString("%1\nTime: %2 ns\nFrame: %3\nAverage APL: %4\nAverage Thickness: %5").arg(name).arg(time / 1000).arg(frame).arg(avg_apl).arg(avg_thickness);
//    ml->setText(voro_info);
}



void VoronoiDock::fill_averages()
{
    double avg_area = 0, avg_thickness = 0, stdev_area = 0, stdev_thickness = 0, sel_area = 0, sel_thickness = 0, stdev_sel_area = 0, stdev_sel_thickness = 0;
    int total_count = 0, selected_count = 0;
    // averages
    for (QTreeWidgetItemIterator it(lipid_properties, QTreeWidgetItemIterator::NoChildren); *it; it++)
    {
        avg_area = avg_area + (*it)->text(3).toDouble();  // Area
        avg_thickness = avg_thickness + (*it)->text(5).toDouble();  // Thickness
        if ((*it)->isSelected())
        {
            sel_area = sel_area + (*it)->text(3).toDouble();  // Area
            sel_thickness = sel_thickness + (*it)->text(5).toDouble();  // Thickness
            selected_count++;
        }
        total_count++;
    }
    avg_area = avg_area / total_count;
    avg_thickness = avg_thickness / total_count;

    // standard deviation
    for (QTreeWidgetItemIterator it(lipid_properties, QTreeWidgetItemIterator::NoChildren); *it; it++)
    {
        stdev_area = stdev_area + pow((*it)->text(3).toDouble() - avg_area, 2);
        stdev_thickness = stdev_thickness + pow((*it)->text(5).toDouble() - avg_thickness, 2);
        if ((*it)->isSelected())
        {
            stdev_sel_area = stdev_sel_area + pow((*it)->text(3).toDouble() - sel_area, 2);
            stdev_sel_thickness = stdev_sel_thickness + pow((*it)->text(5).toDouble() - sel_thickness, 2);
        }
    }
    stdev_area = sqrt(stdev_area / total_count);
    stdev_thickness = sqrt(stdev_thickness / total_count);

    if (selected_count > 0)
    {
        sel_area = sel_area / selected_count;
        sel_thickness = sel_thickness / selected_count;
        QTableWidgetItem *sel_area_item = new QTableWidgetItem();
        sel_area_item->setData(Qt::DisplayRole, sel_area);
        QTableWidgetItem *sel_thickness_item = new QTableWidgetItem();
        sel_thickness_item->setData(Qt::DisplayRole, sel_thickness);
        averages_table->setItem(2, 1, sel_area_item);
        averages_table->setItem(2, 3, sel_thickness_item);

        stdev_sel_area = sqrt(stdev_sel_area / selected_count);
        stdev_sel_thickness = sqrt(stdev_sel_thickness / selected_count);
        QTableWidgetItem *sel_stdev_area_item = new QTableWidgetItem();
        sel_stdev_area_item->setData(Qt::DisplayRole, stdev_sel_area);
        QTableWidgetItem *sel_stdev_thickness_item = new QTableWidgetItem();
        sel_stdev_thickness_item->setData(Qt::DisplayRole, stdev_sel_thickness);
        averages_table->setItem(2, 2, sel_stdev_area_item);
        averages_table->setItem(2, 4, sel_stdev_thickness_item);
    }
    else
    {
        averages_table->setItem(2, 1, new QTableWidgetItem("N/A", Qt::DisplayRole));
        averages_table->setItem(2, 2, new QTableWidgetItem("N/A", Qt::DisplayRole));
        averages_table->setItem(2, 3, new QTableWidgetItem("N/A", Qt::DisplayRole));
        averages_table->setItem(2, 4, new QTableWidgetItem("N/A", Qt::DisplayRole));
    }

    QTableWidgetItem *area_item = new QTableWidgetItem();
    area_item->setData(Qt::DisplayRole, avg_area);
    QTableWidgetItem *thickness_item = new QTableWidgetItem();
    thickness_item->setData(Qt::DisplayRole, avg_thickness);

    QTableWidgetItem *stdev_area_item = new QTableWidgetItem();
    stdev_area_item->setData(Qt::DisplayRole, stdev_area);
    QTableWidgetItem *stdev_thickness_item = new QTableWidgetItem();
    stdev_thickness_item->setData(Qt::DisplayRole, stdev_thickness);

    averages_table->setItem(1, 1, area_item);
    averages_table->setItem(1, 2, stdev_area_item);
    averages_table->setItem(1, 3, thickness_item);
    averages_table->setItem(1, 4, stdev_thickness_item);
}



void VoronoiDock::setCellColorsByType()
{
    RCList.clear();

    QTreeWidgetItemIterator it(lipid_properties,
                               QTreeWidgetItemIterator::NotSelectable);
    while (*it)
    {
        if((*it)->parent()
                && ((*it)->parent()->text(0).compare("Lipids")==0
                    ||(*it)->parent()->text(0).compare("Proteins")==0))
        {
            QString aa =  (*it)->text(0);
            QBrush ff = (*it)->background(0);
            QColor col = ff.color();
            RCList.push_back(qMakePair(aa,col));
        }
        it++;
    }
}


void VoronoiDock::fill_first()
{
    QRectF ff = voronoi_view->scene()->sceneRect();
    voronoi_view->scene()->setSceneRect(ff);
    lipid_properties->setEnabled(true);
    voronoi_view->setEnabled(true);
}



void VoronoiDock::update(int controller_frame, int max_frame)
{
    int frame = 0;
    unsigned int *sync_frames = (*vcores)[memID]->get_sync_frames();
    if (max_frame != 0)
    {
        frame = (int(sync_frames[0]) + controller_frame * int(sync_frames[1] - sync_frames[0]) / max_frame);
    }
    currentframe = frame;
    UpdateTreeandView();
}


void VoronoiDock::UpdateTreeandView()
{
    // Called upon frame or leaflet change
    voronoi_view->scene()->blockSignals(true);
    voronoi_diagram.clear();
    lipid_properties->blockSignals(true);

    get_tree_selections();
    update_globals();

    actuallayer = (*vcores)[memID]->framemembrans[currentframe].leaflets[active_leaflet_];

    int coloringMethod = 2;

    QList<int>atomlistkeys = actuallayer->QHside.keys();

    QList<int> oldnumbers = cellandTree->communicator.keys();
    for (int j = 0 ; j < oldnumbers.size(); j++)
    {
        // Remove lipids that will no longer be part of the layer
        if(!atomlistkeys.contains(oldnumbers[j]))
        {
            voronoi_view->scene()->removeItem(cellandTree->communicator[oldnumbers[j]].cell);
            delete cellandTree->communicator.find(oldnumbers[j]).value().cell;
            QTreeWidgetItem *item = cellandTree->communicator[oldnumbers[j]].item;
            QTreeWidgetItem *parent = item->parent();
            if (parent != nullptr)
                parent->removeChild(item);
            delete cellandTree->communicator.find(oldnumbers[j]).value().item;
            cellandTree->deleteEntry(oldnumbers[j]);
        }
    }

    set_margins(globalminarea,
                      globalmaxarea,
                      globalminthick,
                      globalmaxthick);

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
            nvt.item->setData(6, Qt::DisplayRole, nvt.atom->getName());
            nvt.item->setData(7, Qt::DisplayRole, nvt.atom->getX());
            nvt.item->setData(8, Qt::DisplayRole, nvt.atom->getY());
            nvt.item->setData(9, Qt::DisplayRole, nvt.atom->getZ());
        }
        else // Create new cell.
        {
            nvt.atom = &actuallayer->QHside.find(atomlistkeys[i]).value();

            /*Create CELL */
            nvt.cell = new Vcell(linecolor, selectcolor, bgcolor, nvt.atom);
            nvt.cell->setData(0, atomlistkeys[i]);
            nvt.cell->setData(1, bgcolor);
            nvt.cell->setData(2, nvt.atom->getResname());

            voronoi_view->scene()->addItem(nvt.cell);
            /*Create ITEM*/

            QString itemname = nvt.atom->getResname();

            nvt.item = new QTreeWidgetItem;
            nvt.item->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);

            nvt.item->setText(0, itemname);
            nvt.item->setData(1, 0, atomlistkeys[i]);
            nvt.item->setData(4, 0, nvt.atom->getNeighbors());
            nvt.item->setData(2, 0, nvt.atom->getResNumber());
            nvt.item->setData(3, 0, nvt.atom->getArea());
            nvt.item->setData(5, 0, nvt.atom->getThick());
            nvt.item->setData(6, 0, nvt.atom->getName());
            nvt.item->setData(7, 0, nvt.atom->getX());
            nvt.item->setData(8, 0, nvt.atom->getY());
            nvt.item->setData(9, 0, nvt.atom->getZ());

            // Set elements to selected if top level item is checked
            for (int jt =0 ; jt < toplist.size(); jt++)
            {
                QString mname =  toplist[jt]->data(0,0).toString();

                if(mname.compare(itemname)==0)
                {

                    toplist[jt]->addChild(nvt.item);

                    if(toplist[jt]->checkState(1)==Qt::Checked)
                    {
                        nvt.item->setSelected(true);
                        nvt.cell->setSelected(true);
                    }
                    break;
                }
            }
            // Keep previous selection
//            for (QTreeWidgetItemIterator it(selectionTree->moleculeTree,  QTreeWidgetItemIterator::NoChildren); *it; it++)
//            {
//                if (numbers.contains((*it)->text(1).toInt()))
//                    (*it)->setSelected(true);
//            }
        }

        nvt.cell->pencolor= linecolor;
        nvt.cell->brushcolor = selectcolor;

        nvt.cell->setData(1, bgcolor);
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

        nvt.calc_colors(rcolor,
                        globalmaxarea,
                        globalminarea,
                        globalmaxthick,
                        globalminthick);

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

        cellandTree->communicator.insert(nvt.atom->getNumber(), nvt);
        nvt.cell->changedat(nvt.atom);
        voronoi_diagram1.push_back(nvt.cell);
    }
//    set_zoom();
    selectCriteria();
    update_info((*vcores)[memID]->name(),
                      (*vcores)[memID]->framemembrans[currentframe].time,
                      (*vcores)[memID]->framemembrans[currentframe].framenr,
                      (*vcores)[memID]->framemembrans[currentframe].leaflets[active_leaflet_]->avg_apl(),
                      (*vcores)[memID]->framemembrans[currentframe].leaflets[active_leaflet_]->avg_thickness());
    frame = currentframe;
    voronoi_view->scene()->blockSignals(false);
    fill_averages();
    lipid_properties->blockSignals(false);
}


void VoronoiDock::set_margins(double min_area, double max_area, double min_thickness, double max_thickness)
{
    this->minarea = max(0.0, min_area);
    this->maxarea = max(0.0, max_area);
    this->minthick = max(0.0, min_thickness);
    this->maxthick = max(0.0, max_thickness);
}


void VoronoiDock::updatelegend(int method)
{
    double minv = 0;
    double maxv = 0;

    switch (method) {
    case 2: // area
        maxv = maxarea;
        minv = minarea;
        break;
    case 3: // neighbours
        maxv = 12;
        minv = 3;
        break;
    case 4: // thickness
        maxv = maxthick;
        minv = minthick;
        break;
    }

    QString bbound;
    bbound.setNum(minv, 'g', 2);
    QString abound;
    abound.setNum(maxv, 'g', 2);
    min_legend_value->setText(bbound);
    max_legend_value->setText(abound);
    scale_markings->setStyleSheet(colorGradients.current_gradient());
}


void VoronoiDock::getSelectedNumbers(QList<int> &nums)
{
    get_tree_selections();
    nums = numbers;
}


void VoronoiDock::SelectmatchCriterion_List(QList<Criterion> critlist, bool and_or)
{
    voronoi_view->scene()->blockSignals(true);
    lipid_properties->blockSignals(true);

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
    voronoi_view->scene()->blockSignals(false);
    lipid_properties->blockSignals(false);
}


void VoronoiDock::set_leaflet_names(QStringList leaflet_names)
{
    leaflet_selection->insertItems(0, leaflet_names);
    leaflet_selection->setEnabled(true);
}


void VoronoiDock::setselect(int number)
{
    QList<QGraphicsItem*> items = voronoi_view->scene()->items();
    int x = items.size();

    for(int i = 0; i< x; i++)
    {
        if(items[i]->data(0) == number)
        {
            items[i]->setSelected(true);
            return;
        }
    }
}


void VoronoiDock::setunselect(int number)
{
    QList<QGraphicsItem*> items = voronoi_view->scene()->items();
    int x = items.size();
    for(int i = 0; i< x; i++)
    {
        if(items[i]->data(0)==number)
        {
            items[i]->setSelected(false);
            return;
        }
    }
}


void VoronoiDock::clearScene()
{
    QList<QGraphicsItem *> list = voronoi_view->scene()->items();
    QList<QGraphicsItem *>::Iterator it;
    for ( it = list.begin(); it != list.end(); ++it )
    {
        if ( *it )
        {
            voronoi_view->scene()->removeItem(*it);
            delete *it;
        }
    }
    scenes.clear();
    framenum = 0;
    currentframe = 0;
}


bool VoronoiDock::clear()
{
    QList<QGraphicsItem *> list = voronoi_view->scene()->items();
    QList<QGraphicsItem *>::Iterator it;
    for ( it = list.begin(); it != list.end(); ++it )
    {
        if ( *it )
        {
            voronoi_view->scene()->removeItem(*it);
            delete *it;
        }
    }
    scenes.clear();
    voronoi_view->scene()->clear();

    lines.clear();
    return true;
}


void VoronoiDock::meta_labels()
{
    ml = new QGraphicsSimpleTextItem("");
    // reflect horizontally
    QTransform reflect_transform(1, 0, 0, -1, 0, 0);
    ml->setTransform(reflect_transform);

    int width = voronoi_view->viewport()->width();
    QPointF p = voronoi_view->mapToScene(width - 200, 10);
    ml->setPos(p);
    voronoi_view->scene()->addItem(ml);
}


void VoronoiDock::showLayers(QHash<int,Atom> *atomlist)
{
    QList<int> oldkeys = childlist.keys();
    QList<int> newkeys = atomlist->keys();
    for (int ix = 0 ; ix < oldkeys.size();ix++)
    {
        if(!newkeys.contains(oldkeys[ix]))
        {
            QTreeWidgetItem *item = childlist.take(oldkeys[ix]);
            QTreeWidgetItem *parent = item->parent();
            parent->removeChild(item);
            delete(item);
        }
    }
    for (int i = 0 ; i < newkeys.size(); i++)
    {
        if(childlist.find(newkeys[i])!=childlist.end())
        {
            childlist[newkeys[i]]->setData(2, 0, (*atomlist)[newkeys[i]].getResNumber());
            childlist[newkeys[i]]->setData(3, 0, (*atomlist)[newkeys[i]].getArea());
            childlist[newkeys[i]]->setData(4, 0, (*atomlist)[newkeys[i]].getNeighbors());
            childlist[newkeys[i]]->setData(5, 0, (*atomlist)[newkeys[i]].getThick());
            childlist[newkeys[i]]->setData(6, 0, (*atomlist)[newkeys[i]].getName());
            childlist[newkeys[i]]->setData(7, 0, (*atomlist)[newkeys[i]].getX());
            childlist[newkeys[i]]->setData(8, 0, (*atomlist)[newkeys[i]].getY());
            childlist[newkeys[i]]->setData(9, 0, (*atomlist)[newkeys[i]].getZ());
        }
        else
        {
            QString itemname = ((((*atomlist)[newkeys[i]].getResname())));
            for (int j = 0; j < toplist.size(); j++)
            {
                QString mname = toplist[j]->data(0, 0).toString();
                if(mname == itemname)
                {
                    QTreeWidgetItem *item = new QTreeWidgetItem;
                    item->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
                    item->setText(0, itemname);
                    item->setData(1, 0, newkeys[i]);
                    item->setData(2, 0, (*atomlist)[newkeys[i]].getResNumber());
                    item->setData(3, 0, (*atomlist)[newkeys[i]].getArea());
                    item->setData(4, 0, (*atomlist)[newkeys[i]].getNeighbors());
                    item->setData(5, 0, (*atomlist)[newkeys[i]].getThick());
                    item->setData(6, 0, (*atomlist)[newkeys[i]].getName());
                    item->setData(7, 0, (*atomlist)[newkeys[i]].getX());
                    item->setData(8, 0, (*atomlist)[newkeys[i]].getY());
                    item->setData(9, 0, (*atomlist)[newkeys[i]].getZ());
                    toplist[j]->addChild(item);
                    if(toplist[j]->checkState(1)==Qt::Checked)
                        item->setSelected(true);
                    childlist[newkeys[i]]=item;
                    break;
                }
            }
        }
    }
}


void VoronoiDock::makeParents(QStringList *Lipidlist, QStringList *chainnames)
{
    residues.append(*Lipidlist);
    residues.append(*chainnames);
    lipid_properties->clear();
    QTreeWidgetItem *top1 = new QTreeWidgetItem;
    top1->setText(0, "Proteins");
    top1->setBackground(0,Qt::white);
    lipid_properties->addTopLevelItem(top1);

    QTreeWidgetItem *top2 = new QTreeWidgetItem;
    top2->setText(0, "Lipids");
    top2->setBackground(0,Qt::white);
    lipid_properties->addTopLevelItem(top2);

    for(int i = 0 ; i < Lipidlist->size(); i++)
    {
        QString mname = (*Lipidlist)[i];
        QTreeWidgetItem *top = new QTreeWidgetItem;
        top->setFlags(Qt::ItemIsEnabled|Qt::ItemIsUserCheckable);
        top->setCheckState(1, Qt::Unchecked);
        top->setText(0, mname);
        top->setBackground(0,Qt::white);
        toplist.push_back(top);
        top2->addChild(top);
    }

    for(int i  = 0 ; i < chainnames->size() ; i++)
    {
        QString mname = (*chainnames)[i];

        QTreeWidgetItem *top = new QTreeWidgetItem;
        top->setFlags(Qt::ItemIsEnabled|Qt::ItemIsUserCheckable);
        top->setCheckState(1, Qt::Unchecked);
        top->setText(0, mname);
        top->setBackground(0,Qt::white);
        toplist.push_back(top);
        top1->addChild(top);
    }
}


void VoronoiDock::addCriteria(QString a)
{
    QStringList allitems;
    for(int i = 0 ; i < criteriaselection->count(); i++)
    {
        allitems.append(criteriaselection->itemText(i));
    }
    if(!allitems.contains(a))
        criteriaselection->addItem(a);

    emit critcreate(side);
}


void VoronoiDock::showCriteriamaker()
{
    CriterionWidget *critmaker = new CriterionWidget(residues, *criterias);
    connect(critmaker,SIGNAL(criteriacreated(QString)),this,SLOT(addCriteria(QString)));
    QString name("Criterion ");
    int num = criteriaselection->count();
    QString numstr;
    numstr.setNum(num);
    name += numstr;
    critmaker->criterionName->setText(name);
    critmaker->show();
}


void VoronoiDock::setcoloringMethod()
{
    if(vp->isVisible())
        vp->coloringmethod = coloringmethod->currentIndex();

    if (coloringmethod->currentIndex() == 1)  // residue
        setCellColorsByType();

    UpdateView();
    setColors(coloringmethod->currentIndex());
    lipid_properties->blockSignals(false);
}


void VoronoiDock::UpdateView()
{
    update_globals();
    int coloringMethod = coloringmethod->currentIndex();
    QHash<int,VT>::iterator it;
    for(it = cellandTree->communicator.begin(); it != cellandTree->communicator.end(); it++)
    {
        VT *nvt = &it.value();
        nvt->cell->pencolor= linecolor;
        nvt->cell->brushcolor = selectcolor;

        nvt->cell->setData(1, bgcolor);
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
        nvt->calc_colors(rcolor,
                         globalmaxarea,
                         globalminarea,
                         globalmaxthick,
                         globalminthick);

        set_margins(globalminarea,
                    globalmaxarea,
                    globalminthick,
                    globalmaxthick);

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
}


void VoronoiDock::set_leaflet()
{
    cellandTree->clear();
    active_leaflet_ = leaflet_selection->currentText();
    if (active_leaflet_ == "upside")
        side = 0;
    else
        side = 1;
    clearScene();
    clear();
    makeParents(&(*vcores)[memID]->lipids[active_leaflet_],
                &(*vcores)[memID]->peptidenames);
    UpdateTreeandView();
}


void VoronoiDock::setValues(double _maxarea,
                            double _minarea,
                            double _maxthick,
                            double _minthick)
{
    maxarea = _maxarea;
    minarea = _minarea;
    minthick = _minthick;
    maxthick =_maxthick;
}


void VoronoiDock::setColors()
{
    vp->coloringmethod = coloringmethod->currentIndex();
    vp->setWindowFlags(Qt::Window);
    vp->show();
}


void VoronoiDock::TreeSelectionsUpdate(QTreeWidgetItem *item)
{
    lipid_properties->blockSignals(true);
    voronoi_view->scene()->blockSignals(true);

    if(item->childCount() != 0)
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

    lipid_properties->blockSignals(false);
    voronoi_view->scene()->blockSignals(false);
}


void VoronoiDock::setCheck()
{
    voronoi_view->scene()->blockSignals(true);
    for(QHash<int,VT>::Iterator it = cellandTree->communicator.begin();
        it != cellandTree->communicator.end(); it++)
    {
        if(it->item->isSelected())
            it->cell->setSelected(true);
        else
            it->cell->setSelected(false);
    }
    voronoi_view->scene()->blockSignals(false);
}


void VoronoiDock::setViewSelect()
{
    criteriaselection->setCurrentIndex(0);
    voronoi_view->scene()->blockSignals(true);
    lipid_properties->blockSignals(true);

    QList<QGraphicsItem*>items = voronoi_view->scene()->items();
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
    voronoi_view->scene()->blockSignals(false);
    fill_averages();
    lipid_properties->blockSignals(false);
    emit selection_changed(view_id_);
}


void VoronoiDock::exportImage()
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
        const char myChar = *(ext.toStdString().c_str());

        QSize size = voronoi_view->rect().size();
        size.scale(2592, 1944, Qt::KeepAspectRatio);

        QImage img2(size, QImage::Format_ARGB32);
        QPainter p2(&img2);
        p2.setRenderHint(QPainter::Antialiasing);

        voronoi_view->render(&p2);
        p2.end();
        QImage img3 = img2;
        int dpm = int(600.0 / 0.0254); // ~600 DPI
        img3.setDotsPerMeterX(dpm);
        img3.setDotsPerMeterY(dpm);
        img3.save(fileName, &myChar);
    }
}


void VoronoiDock::setItemcolor()
{
   coloringmethod->blockSignals(true);
   coloringmethod->setCurrentIndex(1);
   setcoloringMethod();
   coloringmethod->blockSignals(false);
}


void VoronoiDock::exportDat()
{
    QStringList allitems;
    for(int i = 0 ; i < criteriaselection->count(); i++)
    {
        allitems.append(criteriaselection->itemText(i));
    }
    get_tree_selections();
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


void VoronoiDock::setColors(int method)
{
    QHash<int,VT>::iterator it;
    for(it = treeandCell->communicator.begin(); it != treeandCell->communicator.end(); it++)
    {
        switch (method)
        {
        case 0:
            it->item->setBackground(0,Qt::white);
            break;
        case 1:   // residue
            it->item->setBackground(0,it->Residuecolor);
            break;
        case 2:  // area
            it->item->setBackground(0,it->Areacolor);
            break;
        case 3:  // neighbours
            it->item->setBackground(0,it->NcColor);
            break;
        case 4:  // thickness
            it->item->setBackground(0,it->Thickcolor);
            break;
        }
    }
}


//===================================================================================
//===================================================================================
//===================================================================================


VoronoiGraphicsView::VoronoiGraphicsView(VoronoiDock *parent) : QGraphicsView(parent)
{
    this->_parent = parent;
    _drag = false;
    setScene(new QGraphicsScene());
    setBackgroundBrush(Qt::white);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setRenderHint(QPainter::Antialiasing, true);
    setTransform(QTransform(parent->scale_factor, 0, 0, -parent->scale_factor, 0, 0));
    _grid = new Grid(QColor(0, 0, 0, 100));
    _grid->set_bounds(viewport()->rect());
    scene()->addItem(_grid);
    _sim_info_item = new SimInfoItem("Argh");
    scene()->addItem(_sim_info_item);

    _legend = new Legend(0, 10);
    scene()->addItem(_legend);

    // context menu
    _context_menu = new QMenu();
    _coloring_action = _context_menu->addAction("Color");
    _toggle_grid_action = _context_menu->addAction("Grid");
    _toggle_grid_action->setCheckable(true);
    _toggle_grid_action->setChecked(true);
    _toggle_legend_action = _context_menu->addAction("Legend");
    _toggle_legend_action->setCheckable(true);
    _toggle_legend_action->setChecked(true);
    _export_img_action = _context_menu->addAction("Export Image");
    _export_file_action = _context_menu->addAction("Export txt/xml");
    connect(_toggle_grid_action, &QAction::triggered, this, &VoronoiGraphicsView::toggle_grid);
    connect(_export_img_action, &QAction::triggered, parent, &VoronoiDock::exportImage);
    connect(_toggle_legend_action, &QAction::triggered, this, &VoronoiGraphicsView::toggle_legend);
    // TODO: get autocomputeSceneSize to work correctly and use it
//    connect(scene(), &QGraphicsScene::changed, this, &VoronoiGraphicsView::autocomputeSceneSize);
}


void VoronoiGraphicsView::resizeEvent(QResizeEvent *event)
{
    QSize viewport_size = event->size();
    int vp_width = viewport_size.width();
    int vp_height = viewport_size.height();
    QRectF expanded_scene_rect(mapToScene(-vp_width, -vp_height), mapToScene(rect().bottomRight() + QPoint(vp_width, vp_height)));
    setSceneRect(expanded_scene_rect);
    _update_grid();
    _update_voro_info();
    _update_legend();
}


void VoronoiGraphicsView::wheelEvent(QWheelEvent *event)
{
    if(event->delta() > 0) // Zoom in
        _parent->scale_factor = _parent->scale_factor * 1.1;
    else
        _parent->scale_factor = _parent->scale_factor / 1.1;

    setTransform(QTransform(_parent->scale_factor, 0, 0, -_parent->scale_factor, 0, 0));
    _update_grid();
    _update_voro_info();
    _update_legend();
}


void VoronoiGraphicsView::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::MiddleButton)
    {
        QMouseEvent fake(event->type(), event->pos(), Qt::LeftButton, Qt::LeftButton, event->modifiers());
        setDragMode(QGraphicsView::ScrollHandDrag);
        setInteractive(false);
        _drag = true;
        QGraphicsView::mousePressEvent(&fake);
    }
    else if (event->button() == Qt::RightButton)
    {
        _context_menu->popup(mapToGlobal(event->pos()));
    }
    else if (event->button() == Qt::LeftButton)
    {
        setDragMode(QGraphicsView::RubberBandDrag);
        QGraphicsView::mousePressEvent(event);
    }
    else
        QGraphicsView::mousePressEvent(event);
}


void VoronoiGraphicsView::mouseMoveEvent(QMouseEvent* event)
{
    if (_drag)
    {
        scene()->update(mapToScene(rect()).boundingRect());
        QMouseEvent fake(event->type(), event->pos(), Qt::LeftButton, Qt::LeftButton, event->modifiers());
        QGraphicsView::mouseMoveEvent(&fake);
        _update_grid();
        _update_voro_info();
        _update_legend();
    }
    else
        QGraphicsView::mouseMoveEvent(event);
}


void VoronoiGraphicsView::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::MiddleButton)
    {
        QMouseEvent fake(event->type(), event->pos(), Qt::LeftButton, Qt::LeftButton, event->modifiers());
        setDragMode(QGraphicsView::NoDrag);
        setInteractive(true);
        _drag = false;
        QGraphicsView::mouseReleaseEvent(&fake);
    }
    else if (event->button() == Qt::LeftButton)
    {
        QGraphicsView::mouseReleaseEvent(event);
        setDragMode(QGraphicsView::NoDrag);
    }
    else
        QGraphicsView::mouseReleaseEvent(event);
}


void VoronoiGraphicsView::autocomputeSceneSize(const QList<QRectF>& /* region */)
{
    // Change the size of scene rect dynamically to enable endless panning
    // Widget viewport recangle
    QRectF widget_rect_in_scene(mapToScene(-500, -500), mapToScene(rect().bottomRight() + QPoint(500, 500)));
    // Copy the new size from the old one
    QPointF new_top_left(sceneRect().topLeft());
    QPointF new_bottom_right(sceneRect().bottomRight());

    // Check that the scene has a bigger limit in the top side
    if (sceneRect().top() > widget_rect_in_scene.top())
        new_top_left.setY(widget_rect_in_scene.top());

    // Check that the scene has a bigger limit in the bottom side
    if (sceneRect().bottom() < widget_rect_in_scene.bottom())
        new_bottom_right.setY(widget_rect_in_scene.bottom());

    // Check that the scene has a bigger limit in the left side
    if (sceneRect().left() > widget_rect_in_scene.left())
        new_top_left.setX(widget_rect_in_scene.left());

    // Check that the scene has a bigger limit in the right side
    if (sceneRect().right() < widget_rect_in_scene.right())
        new_bottom_right.setX(widget_rect_in_scene.right());

    // Set new scene size
    setSceneRect(QRectF(new_top_left, new_bottom_right));
}


void VoronoiGraphicsView::toggle_grid()
{
    _grid->toggle_grid();
    scene()->update();
}


void VoronoiGraphicsView::toggle_legend()
{
    if (_legend->isVisible())
        _legend->setVisible(false);
    else
        _legend->setVisible(true);
    scene()->update();
}


void VoronoiGraphicsView::toggle_info()
{
    if (_sim_info_item->isVisible())
        _sim_info_item->setVisible(false);
    else
        _sim_info_item->setVisible(true);
    scene()->update();
}


void VoronoiGraphicsView::_update_grid()
{
    _grid->scale_factor = _parent->scale_factor;
    QRect vp_rect = viewport()->rect();
    QPointF a = mapToScene(vp_rect.topLeft());
    QPointF b = mapToScene(vp_rect.bottomRight());
    _grid->set_bounds(a.x(), b.y(), b.x() - a.x(),  -b.y() + a.y());
}


void VoronoiGraphicsView::_update_voro_info()
{
    QPointF vp_top_right = mapToScene(viewport()->rect().topRight());
    QPointF pos = QPointF(vp_top_right.x() - _sim_info_item->boundingRect().width() / _parent->scale_factor, vp_top_right.y());  // mapToScene(vp.topLeft());
    _sim_info_item->setTransform(QTransform(1 / _parent->scale_factor, 0, 0, -1 / _parent->scale_factor, pos.x(), pos.y()));
}


void VoronoiGraphicsView::_update_legend()
{
    QPointF vp_top_left = mapToScene(viewport()->rect().topLeft());
    QPointF pos = QPointF(vp_top_left.x() + 50 / _parent->scale_factor, vp_top_left.y() + _legend->boundingRect().height() / _parent->scale_factor);
    _legend->setTransform(QTransform(1 / _parent->scale_factor, 0, 0, -1 / _parent->scale_factor, pos.x(), pos.y()));
}

