#include "gui/selectiontree.h"
#include <QtGui>
#include <QHBoxLayout>
#include <QVBoxLayout>

#include "coredata/molecule.h"
#include <string>
#include <stdio.h>



SelectionTree::SelectionTree(core *simulation, QWidget *parent)
    : QWidget(parent)
{
    this->simulation = simulation;
    moleculeTree = new customtree(this);

    moleculeTree->setSortingEnabled(true);
    moleculeTree->setSelectionMode(QAbstractItemView::MultiSelection);


    QStringList headerlist;
    headerlist.append("Types");
    headerlist.append("Atomnumber");
    headerlist.append("Residuenumber");

    QString area = "Area ( ";
    area += "nm";
    area +=  QChar(178);
    area += QString(" )");
    headerlist.append(area);
    headerlist.append("Neigb.");
    headerlist.append("Thick (nm)");

    headerlist.append("Key Atom");
    headerlist.append("X");
    headerlist.append("Y");
    headerlist.append("Z");

    moleculeTree->setHeaderLabels(headerlist);

    criteriaselection = new QComboBox;
    criteriaselection->addItem("No criteria");
    makeCriteria = new QPushButton;
    makeCriteria->setText("New selection model");

    QHBoxLayout *criterialayout = new QHBoxLayout;

    criterialayout->addWidget(criteriaselection);
    criterialayout->addWidget(makeCriteria);

    QVBoxLayout *treerun = new QVBoxLayout;
    treerun->addLayout(criterialayout);
    treerun->addWidget(moleculeTree);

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

    setLayout(treerun);
}


void SelectionTree::makeParents(QStringList *Lipidlist, QStringList *chainnames)
{
    residues.append(*Lipidlist);
    residues.append(*chainnames);
    moleculeTree->clear();
    QTreeWidgetItem *top1 = new QTreeWidgetItem;
    top1->setText(0, "Proteins");
    top1->setBackground(0,Qt::white);
    moleculeTree->addTopLevelItem(top1);

    QTreeWidgetItem *top2 = new QTreeWidgetItem;
    top2->setText(0, "Lipids");
    top2->setBackground(0,Qt::white);
    moleculeTree->addTopLevelItem(top2);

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


void SelectionTree::showLayers(QHash<int,Atom> *atomlist)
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


void SelectionTree::clear()
{
    toplist.clear();
    childlist.clear();
    moleculeTree->clear();
}


void SelectionTree::fill_averages()
{
    double avg_area = 0, avg_thickness = 0, stdev_area = 0, stdev_thickness = 0, sel_area = 0, sel_thickness = 0, stdev_sel_area = 0, stdev_sel_thickness = 0;
    int total_count = 0, selected_count = 0;
    // averages
    for (QTreeWidgetItemIterator it(moleculeTree, QTreeWidgetItemIterator::NoChildren); *it; it++)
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
    for (QTreeWidgetItemIterator it(moleculeTree, QTreeWidgetItemIterator::NoChildren); *it; it++)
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


void SelectionTree::setColors(int method)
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
