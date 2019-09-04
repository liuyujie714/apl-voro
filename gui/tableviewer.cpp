#include "gui/tableviewer.h"
#include <QtGui>

Tableviewer::Tableviewer(unsigned int m, QWidget *parent)
    :QDockWidget(parent)
{
    this->memID = m;
    avgareasmodeldown = new AverageAreasmodellDown();
    avgareamodelup = new AverageAreasmodellUp();

    Upside = new QTableView(this);
    Upside->setSelectionBehavior(QAbstractItemView::SelectRows);

    Downside = new QTableView(this);
    Downside->setSelectionBehavior(QAbstractItemView::SelectRows);

    tablesUp = new QTabWidget(this);
    tablesUp->addTab(Upside,"Upside");
    tablesUp->addTab(Downside,"Downside");
    setWidget(tablesUp);
}


void Tableviewer::clear()
{

}


void Tableviewer::getSelections( std::vector<int> *upsideSelected ,std::vector<int> *downsideSelected)
{
    QModelIndexList indexList = Upside->selectionModel()->selectedIndexes();
    int uprow = -1;
    foreach (QModelIndex index, indexList)
    {
        if(uprow != index.row())
        {
        uprow = index.row();
        upsideSelected->push_back(uprow);
        }


    }
    QModelIndexList indexListD = Downside->selectionModel()->selectedIndexes();
    int downrow= -1;
    foreach (QModelIndex index, indexListD)
    {
        if(downrow != index.row())
        {
        downrow = index.row();
        downsideSelected->push_back(downrow);
        }

    }
}

void Tableviewer::closeEvent(QCloseEvent *event)
{
    emit closing();
    event->accept();
}

void Tableviewer::set_membrane(QHash<int, Membran> *m)
{
    this->avgareasmodeldown->mems = m;
    this->avgareasmodeldown->mems = m;
}

unsigned int Tableviewer::get_mem_id()
{
    return this->memID;
}
