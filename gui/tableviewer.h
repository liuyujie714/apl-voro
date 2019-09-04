#ifndef TABLEVIEWER_H
#define TABLEVIEWER_H

#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include "coredata//atom.h"
#include "gui/datamodels/averageareasmodelldown.h"
#include "gui/datamodels/averageareasmodellup.h"


/**
 * @brief
 *
 */
/*!
 \brief

*/
class Tableviewer : public QDockWidget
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
    Tableviewer(unsigned int m, QWidget *parent = 0);
    QTabWidget *tablesUp; /**< TODO */ /*!< TODO */
    QTableView *Upside,*Downside; /**< TODO */ /*!< TODO */
    AverageAreasmodellUp *avgareamodelup; /**< TODO */ /*!< TODO */
    AverageAreasmodellDown *avgareasmodeldown; /**< TODO */ /*!< TODO */

    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void clear();
    /**
     * @brief
     *
     * @param upsideSelected
     * @param downsideSelected
     */
    /*!
     \brief

     \param upsideSelected
     \param downsideSelected
    */
    void getSelections( std::vector<int> *upsideSelected ,std::vector<int> *downsideSelected);

    void set_membrane(QHash<int, Membran> *m);

    unsigned int get_mem_id();

private:
    /**
     * @brief
     *
     * @param event
     */
    /*!
     \brief

     \param event
    */
    void closeEvent(QCloseEvent *event);

    unsigned int memID;
signals:
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void closing();

 };
#endif
