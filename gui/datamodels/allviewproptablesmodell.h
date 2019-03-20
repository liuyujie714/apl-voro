#ifndef ALLVIEWPROPTABLESMODELL_H
#define ALLVIEWPROPTABLESMODELL_H

#include <QAbstractTableModel>
#include "coredata/membran.h"

/*!
 \brief

*/
class allViewPropTablesmodell: public QAbstractTableModel
{
public:

/*!
 \brief

*/
    allViewPropTablesmodell();

    /*!
     \brief

     \param parent
     \return int
    */



    void clear();



    int rowCount(const QModelIndex& parent) const;

    /*!
     \brief

     \param parent
     \return int
    */
    int columnCount(const QModelIndex& parent) const;

    /*!
     \brief

     \param index
     \param role
     \return QVariant
    */
    QVariant data(const QModelIndex& index, int role) const;

    /*!
     \brief

     \param section
     \param orientation
     \param role
     \return QVariant
    */
    QVariant headerData(int section, Qt::Orientation orientation, int role) const;
    QHash<int,Atom> *mem; /**< TODO */ /*!< TODO */
};

#endif // ALLVIEWPROPTABLES_H
