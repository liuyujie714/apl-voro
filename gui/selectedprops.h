#ifndef SELECTEDPROPS_H
#define SELECTEDPROPS_H
#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include <QTableView>
#include <QLabel>
#include <QPushButton>
#include "coredata/atom.h"
#include "coredata/core.h"
/**
 * @brief
 *
 */
/*!
 \brief

*/
class selectedprops : public QWidget
{
    Q_OBJECT
public:
/**
 * @brief
 *
 * @param parent
 */
/*!
 \brief

 \param parent
*/
    selectedprops(QWidget *parent = 0);
    QTableView *Upperselected; /**< TODO */ /*!< TODO */
    QTableView *Downselected; /**< TODO */ /*!< TODO */
    QLabel *labelUp, *labelDown; /**< TODO */ /*!< TODO */
  //  QHash<int,Atom> *mem;
    std::vector<int> selection; /**< TODO */ /*!< TODO */
    core *mycore; /**< TODO */ /*!< TODO */

};

#endif // SELECTEDPROPS_H
