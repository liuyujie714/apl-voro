#ifndef PROPERTYWINDOW_H
#define PROPERTYWINDOW_H
#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include <QPushButton>
#include "allproperties.h"
#include "selectedprops.h"
#include "coredata/membran.h"
#include "gui/datamodels/allviewproptablesmodell.h"
#include "gui/datamodels/selectedpropsmodell.h"

/**
 * @brief
 *
 */
/*!
 \brief

*/
class PropertyWindow: public QWidget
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
    void updatedat(Membran *mem, QList<int> upsidenumbers, QList<int> downsidenumbers);
    PropertyWindow(QWidget *parent = nullptr);
    QTabWidget *tables; /**< TODO */ /*!< TODO */
    selectedprops *selectedMol; /**< TODO */ /*!< TODO */
    AllProperties *allMol; /**< TODO */ /*!< TODO */
    QPushButton *actualFrame;
    //QComboBox *framenumbers;
    std::vector<Membran> *mems; /**< TODO */ /*!< TODO */
    allViewPropTablesmodell *allupmodell; //= new allViewPropTablesmodell;
    allViewPropTablesmodell *allDownmodell;// = new allViewPropTablesmodell;
     QSortFilterProxyModel *proxyUModel;// = new QSortFilterProxyModel(this);
     QSortFilterProxyModel *proxyDModel;// = new QSortFilterProxyModel(this);
     selectedPropsmodell *selectUpmodell;// = new selectedPropsmodell;
     selectedPropsmodell *selectDownmodell;// = new selectedPropsmodell;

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
public slots:

  /*!
   \brief

  */
  void UpdateRequested();
signals:
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void closing();
    void updateRequest();






};

#endif // PROPERTYWINDOW_H
