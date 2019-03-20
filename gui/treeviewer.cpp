#include "treeviewer.h"
#include <QtGui>
#include "coredata/molecule.h"
#include <string>
#include <stdio.h>

Treeviewer::Treeviewer(QWidget *parent)
    : QWidget(parent)
{


    moleculeTree = new QTreeWidget;

    moleculeTree->setSelectionMode(QAbstractItemView::MultiSelection);



    setupTree();

    label = new QLabel;
    label->setText("Select Key-Atoms");



     QVBoxLayout *treerun = new QVBoxLayout;
     treerun->addWidget(label);
     treerun->addWidget(moleculeTree);


    setLayout(treerun);


}




void Treeviewer::FillTree(std::vector<Molecule> atomlist)
{

    moleculeTree->clear();
    QString mnameold ="null";
    for(unsigned int i = 1 ;i < atomlist.size();i++)
    {



        QString str = atomlist[i].getMolname();


        QString mname = str;
        if(str.compare(mnameold) !=0)
        {
            mnameold = mname;
            QTreeWidgetItem *mol = new QTreeWidgetItem;
            mol->setText(0, mname);
            mol->setFlags(Qt::ItemIsUserCheckable|Qt::ItemIsEnabled);

            moleculeTree->addTopLevelItem(mol);

            QList<int> keys = atomlist[i].list.keys();

             qSort(keys.begin(), keys.end());
            for(int ix = 0;ix< keys.size();ix++)
            {
             QTreeWidgetItem *atomItem = new QTreeWidgetItem(mol);
             QString aname((atomlist[i].list[keys[ix]].getName()));
             atomItem->setText(0, aname);
             int x = atomlist[i].list[keys[ix]].getNumber();

             atomItem->setData(1,0,x);

             atomItem->setFlags(Qt::ItemIsUserCheckable|Qt::ItemIsEnabled);
             atomItem->setCheckState(2, Qt::Unchecked);
            }
        }
    }

}



void Treeviewer::clear()
{
    setupTree();
}

void Treeviewer::setupTree()
{
    moleculeTree->clear();
    QStringList headerlist;
    headerlist.append("Molecules");
    headerlist.append("Atomnumber");
    headerlist.append("Include");

    moleculeTree->setHeaderLabels(headerlist);
    QTreeWidgetItem *root = new QTreeWidgetItem;
    root->setText(0,tr("Molecule"));
    moleculeTree->addTopLevelItem(root);

}
