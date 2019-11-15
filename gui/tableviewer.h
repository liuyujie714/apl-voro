#ifndef TABLEVIEWER_H
#define TABLEVIEWER_H

#include <QtWidgets>
#include "coredata/core.h"
#include "gui/datamodels/averageareasmodelldown.h"
#include "gui/datamodels/averageareasmodellup.h"


class Tableviewer : public QDockWidget
{
    Q_OBJECT
public:
    Tableviewer(unsigned int m, QWidget *parent = nullptr);
    void update(core *c);
    unsigned int get_mem_id();

private:
    QTabWidget *tablesUp;
    QTableView *Upside, *Downside;
    AverageAreasmodellUp *avgareamodelup;
    AverageAreasmodellDown *avgareasmodeldown;
    void closeEvent(QCloseEvent *event);
    unsigned int memID;

signals:
    void closing();
};
#endif
