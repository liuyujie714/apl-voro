#ifndef AVERAGEAREASMODELLUP_H
#define AVERAGEAREASMODELLUP_H
#include <QAbstractTableModel>
#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include "coredata/membran.h"

/**
 * @brief
 *
 */
/*!
 \brief

*/
class AverageAreasmodellUp: public QAbstractTableModel
{
public:
/**
 * @brief
 *
 */
/*!
 \brief

*/
  AverageAreasmodellUp();
  /**
   * @brief
   *
   * @param parent
   * @return int
   */
  /*!
   \brief

   \param parent
   \return int
  */
  int rowCount(const QModelIndex& parent) const;
  /**
   * @brief
   *
   * @param parent
   * @return int
   */
  /*!
   \brief

   \param parent
   \return int
  */
  int columnCount(const QModelIndex& parent) const;
  /**
   * @brief
   *
   * @param index
   * @param role
   * @return QVariant
   */
  /*!
   \brief

   \param index
   \param role
   \return QVariant
  */
  QVariant data(const QModelIndex& index, int role) const;
  /**
   * @brief
   *
   * @param section
   * @param orientation
   * @param role
   * @return QVariant
   */
  /*!
   \brief

   \param section
   \param orientation
   \param role
   \return QVariant
  */
  QVariant headerData(int section, Qt::Orientation orientation, int role) const;
  QHash<int,Membran> *mems; /**< TODO */ /*!< TODO */
  QStringList *Upresidues; /**< TODO */ /*!< TODO */
  QList<int> *numbers; /**< TODO */ /*!< TODO */


};


#endif // AVERAGEAREASMODELL_H
