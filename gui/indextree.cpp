#include "indextree.h"


Indextree::Indextree(QWidget *parent) :
    QWidget(parent)
{


    restree = new QTreeWidget;
    okay = new QPushButton;
    okay->setText("Done");

    abort = new QPushButton;
    abort->setText("Abort");

    vdw = new QComboBox;
    vdw->insertItem(0,"van der Waals radii");
    vdw->insertItem(1,"user defined");
    vdw->insertItem(2,"absolute");
    vdw->setCurrentIndex(0);
    connect(vdw,SIGNAL(currentIndexChanged(int)), this,SLOT(vdwcheck(int)) );



    QLabel *TPMOFF = new QLabel;
    TPMOFF->setText("TPIM offset method:");

    upright = new QDoubleSpinBox;
    upright->setMinimum(0.0);
    upright->setValue(0.0);
    upright->setDisabled(true);










    QHBoxLayout *toplayout = new QHBoxLayout;
    toplayout->addWidget(TPMOFF);
    toplayout->addWidget(vdw);
    toplayout->addWidget(upright);

    QWidget *mframe = new QWidget;
    mframe->setLayout(toplayout);



    restree->setSelectionMode(QAbstractItemView::MultiSelection);
    connect(okay,SIGNAL(clicked()),this,SLOT(prot()));
     connect(abort,SIGNAL(clicked()),this,SLOT(close()));


    setupTree();

    label = new QLabel;
    label->setText("Protein Selection");



     QVBoxLayout *treerun = new QVBoxLayout;
     treerun->addWidget(mframe);
     treerun->addWidget(label);
     treerun->addWidget(restree);
     treerun->addWidget(okay);


    setLayout(treerun);


}



void Indextree::vdwcheck(int x)
{
 if (x ==0)
 {
     upright->setEnabled(false);

 }
 else if (x ==1)
 {
     upright->setEnabled(true);

 }
 else if (x ==2)
 {
     upright->setValue(0.0);

     upright->setEnabled(false);

 }
}
void Indextree::prot()
{
    QTreeWidgetItemIterator it(restree);
      while (*it)
      {
          if ((*it)->checkState(1) == Qt::Checked)
          {
              QString V = (*it)->text(0);
              secread(V);
          }


          ++it;
       }


       emit done(vdw->currentIndex(), upright->value(), upright->value());
       close();
}


void Indextree::FillTree(QString _path)
{
    path = _path;
    restree->clear();
    fileread();

    for(int i = 0 ;i < list.size();i++)
    {

        QTreeWidgetItem *mol = new QTreeWidgetItem;


        QString str = list[i];
        mol->setText(0, str);
        mol->setFlags(Qt::ItemIsUserCheckable|Qt::ItemIsEnabled);
        mol->setCheckState(1, Qt::Unchecked);
        restree->addTopLevelItem(mol);



    }

}



void Indextree::clear()
{
    setupTree();
}

void Indextree::setupTree()
{

    QStringList headerlist;
    headerlist.append("Type");
    headerlist.append("Include");

    restree->setHeaderLabels(headerlist);


}
bool Indextree::isSection(QString section, QString line)
{
    if(line.startsWith("["))
    {
        int s = line.size();
        QString foundsec = line.mid(1,s-2).trimmed();
        if(foundsec.compare(section)==0)
            return true;
    }
    return false;

}

void Indextree::fileread()
{
    list.clear();
    QFile file;
    file.setFileName(path);
    ip = new index_parser(file);
    ip->get_content(&list);
    delete(ip);

}

void Indextree::secread(QString V)
{

    QFile file;
    file.setFileName(path);
    ip = new index_parser(file);
    ip->get_content_section(intlist,V);
    delete(ip);

}
