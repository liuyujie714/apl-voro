#include "gui/selectiontree.h"
#include <QtGui>
#include <QHBoxLayout>
#include <QVBoxLayout>

#include "coredata/molecule.h"
#include <string>
#include <stdio.h>



SelectionTree::SelectionTree(QWidget *parent)
    : QWidget(parent)
{

    moleculeTree = new customtree(this);
   // moleculeTree->blockSignals(true);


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
     setLayout(treerun);
 //    setMinimumWidth(300);
   //  setMaximumWidth(300);
     //connect(moleculeTree,SIGNAL(itemSelectionChanged()),this,SLOT(setCheck()));
    // connect(moleculeTree, SIGNAL(customContextMenuRequested(const QPoint &)),this, SLOT(showContextMenu(const QPoint &)));

}

void SelectionTree::makeParents(QStringList *Lipidlist, QStringList *chainnames)
{
    residues.append(*Lipidlist);
    residues.append(*chainnames);
    moleculeTree->clear();
    QTreeWidgetItem *top1 = new QTreeWidgetItem;
    top1->setText(0, "Proteins");
    top1->setBackground(0,Qt::white);
    //toplist.push_back(top1);
    moleculeTree->addTopLevelItem(top1);

    QTreeWidgetItem *top2 = new QTreeWidgetItem;
    top2->setText(0, "Lipids");
    top2->setBackground(0,Qt::white);
    //toplist.push_back(top2);
    moleculeTree->addTopLevelItem(top2);

     for(int i = 0 ; i < Lipidlist->size(); i++)
     {
         QString mname = (*Lipidlist)[i];
       //  qDebug()<<"Lipid :"<< mname;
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
         QString mname = (*chainnames)[i];;

         QTreeWidgetItem *top = new QTreeWidgetItem;
         top->setFlags(Qt::ItemIsEnabled|Qt::ItemIsUserCheckable);
         top->setCheckState(1, Qt::Unchecked);
         top->setText(0, mname);
         top->setBackground(0,Qt::white);
         toplist.push_back(top);
         top1->addChild(top);


        }


}

void SelectionTree::fillFirst(QHash<int,Atom> *atomlist)
{  childlist.clear();
    QHash<int,Atom>::iterator it;
     for(it = atomlist->begin(); it != atomlist->end(); it++)
     {
         QString itemname = (((it->getResname())));
         for (int i =0 ; i < toplist.size(); i++)
         {
             QString mname = toplist[i]->data(0,0).toString();

             if(mname == itemname)
            {
              QTreeWidgetItem *item = new QTreeWidgetItem;
              item->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);

              item->setText(0,itemname);
              item->setData(1,0,it->getNumber());
              item->setData(2,0,it->getResNumber());
              item->setData(3,0,it->getArea());
              item->setData(4,0,it->getNeighbors());
              item->setData(5,0,it->getThick());
              toplist[i]->addChild(item);
              childlist[it->getNumber()]=item;

                  break;
           }

      }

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
           // delete childlist.take(oldkeys[ix]);

        }
    }

     for (int i = 0 ; i < newkeys.size(); i++)
      {

         if(childlist.find(newkeys[i])!=childlist.end())
         {
             (childlist[newkeys[i]])->setData(2,0,(*atomlist)[newkeys[i]].getResNumber());
             (childlist[newkeys[i]])->setData(3,0,(*atomlist)[newkeys[i]].getArea());
             (childlist[newkeys[i]])->setData(4,0,(*atomlist)[newkeys[i]].getNeighbors());
             (childlist[newkeys[i]])->setData(5,0,(*atomlist)[newkeys[i]].getThick());
         }else
         {
             QString itemname = ((((*atomlist)[newkeys[i]].getResname())));
             for (int j =0 ; j < toplist.size(); j++)
             {
                 QString mname = toplist[j]->data(0,0).toString();

                 if(mname == itemname)
                {
                  QTreeWidgetItem *item = new QTreeWidgetItem;
                  item->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);

                  item->setText(0,itemname);
                  item->setData(1,0,newkeys[i]);
                  item->setData(2,0,(*atomlist)[newkeys[i]].getResNumber());
                  item->setData(3,0,(*atomlist)[newkeys[i]].getArea());
                  item->setData(4,0,(*atomlist)[newkeys[i]].getNeighbors());
                  item->setData(5,0,(*atomlist)[newkeys[i]].getThick());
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





void SelectionTree::setColors(int method)
{
    QHash<int,VT>::iterator it;
    for(it = treeandCell->communicator.begin(); it != treeandCell->communicator.end(); it++)
        {
            if(method == 0)
            {
                it->item->setBackground(0,Qt::white);
               // (*it)->setBackground(0,Qt::white);
            }
            if(method == 1) //residue
            {
                it->item->setBackground(0,it->Residuecolor);
                /*
                if((*it)->parent()&&((*it)->parent()->text(0).compare("Lipids")==0))
                {
                    (*it)->setBackground(0,(*it)->background(0));
                }
               else if((*it)->parent()&&((*it)->parent()->text(0).compare("Proteins")==0))
                {
                     (*it)->setBackground(0,(*it)->background(0));
                }
                else
                {
                     (*it)->setBackground(0,Qt::white);
                }
                */
            }
                if(method == 2)//area
                {
                      it->item->setBackground(0,it->Areacolor);
                  /*
                    for(int ix = 0; ix < ACList->size(); ix++)
                    {
                        int d = (*ACList)[ix].first;
                        int c = (*it)->data(1,0).toInt();

                        if(d == c)
                        {
                            (*it)->setBackground(0,(*ACList)[ix].second);

                            break;
                        }

                    }
                    */
                }
                if(method == 3)//neighbours
                {
                     it->item->setBackground(0,it->NcColor);
                     /*
                    for(int ix = 0; ix < NCList->size(); ix++)
                    {
                        if((*it)->parent())
                        {
                        int d = (*NCList)[ix].first;
                        int c = (*it)->data(4,0).toInt();

                        if(d >= c)
                        {
                            (*it)->setBackground(0,(*NCList)[ix].second);
                            break;
                        }
                    }
                    }
                    */
                }
                if(method == 4)//thickness
                {
                    it->item->setBackground(0,it->Thickcolor);
                    /*
                    for(int ix = 0; ix < DCList->size(); ix++)
                    {
                        if((*it)->parent())
                        {
                        int d = (*DCList)[ix].first;
                        int c = (*it)->data(1,0).toInt();

                        if(d == c)
                        {
                            (*it)->setBackground(0,(*DCList)[ix].second);
                            break;
                        }
                        }
                    }
                    */
                }



           // it++;
        }

}
