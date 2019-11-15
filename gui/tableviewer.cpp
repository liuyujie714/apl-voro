#include "gui/tableviewer.h"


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


void Tableviewer::closeEvent(QCloseEvent *event)
{
    emit closing();
    event->accept();
}


void Tableviewer::update(core *c)
{
    avgareamodelup->mems = &c->framemembrans;
    avgareamodelup->Upresidues = &c->residues["upside"];
    avgareamodelup->numbers = &c->ALLupsideAnumbers;
    Upside->setModel(this->avgareamodelup);

    avgareasmodeldown->mems = &c->framemembrans;
    avgareasmodeldown->Downresidues = &c->residues["downside"];
    avgareasmodeldown->numbers = &c->ALLdownsideAnumbers;
    Downside->setModel(this->avgareasmodeldown);
}


unsigned int Tableviewer::get_mem_id()
{
    return this->memID;
}
