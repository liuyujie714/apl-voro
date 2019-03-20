#ifndef ALLPROPERTIES_H
#define ALLPROPERTIES_H
#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include <QTableView>
#include <QLabel>
#include "coredata/membran.h"


/*!
 \brief

*/
class AllProperties: public QWidget
{
    Q_OBJECT
public:

/*!
 \brief

 \param parent
*/
    AllProperties(QWidget *parent = 0);
    std::vector<Membran> *mems; /*!< TODO */
    QTableView *UpsideTable; /*!< TODO */
    QTableView *DownsideTable;  /*!< TODO */
    QLabel *labelUp, *labelDown; /*!< TODO */

    /*!
     \brief

     \param mem
    */
    void setDatas(Membran &mem);
};

#endif // ALLPROPERTIES_H
