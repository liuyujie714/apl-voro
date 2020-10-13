#include "gui/selectedprops.h"


#include <QtGui>
#include <QVBoxLayout>
#include "coredata/molecule.h"
#include <string>
#include <stdio.h>

selectedprops::selectedprops(QWidget *parent)
    : QWidget(parent)
{
    Upperselected = new QTableView(this);
    Downselected = new QTableView(this);









    labelUp = new QLabel;
    labelUp->setText("Upperside");




    labelDown = new QLabel;
    labelDown->setText("Downside");



      QVBoxLayout *upper = new QVBoxLayout;
      upper->addWidget(labelUp);
      upper->addWidget(Upperselected);

      QVBoxLayout *down = new QVBoxLayout;
      down->addWidget(labelDown);
      down->addWidget(Downselected);

     QVBoxLayout *treerun = new QVBoxLayout;
     treerun->addLayout(upper);
     treerun->addLayout(down);


     setLayout(treerun);


}

