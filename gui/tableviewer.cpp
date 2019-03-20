#include "gui/tableviewer.h"
#include <QtGui>

Tableviewer::Tableviewer(QWidget *parent)
    :QWidget(parent)
{

    avgareasmodeldown = new AverageAreasmodellDown();
    avgareamodelup = new AverageAreasmodellUp();

    Upside = new QTableView(this);
    Upside->setSelectionBehavior(QAbstractItemView::SelectRows);

    Downside = new QTableView(this);
    Downside->setSelectionBehavior(QAbstractItemView::SelectRows);



    tablesUp = new QTabWidget(this);
    tablesUp->addTab(Upside,"Upside");
    tablesUp->addTab(Downside,"Downside");



    QVBoxLayout *layout = new QVBoxLayout(this);


    layout->addWidget(tablesUp);

    setLayout(layout);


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
