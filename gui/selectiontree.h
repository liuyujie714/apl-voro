#ifndef SELECTIONTREE_H
#define SELECTIONTREE_H
#include <QWidget>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include <QComboBox>
#include <QPushButton>
#include "coredata/atom.h"
#include "customtree.h"
#include "gui/datamodels/treecellmodell.h"


QT_FORWARD_DECLARE_CLASS(QTreeWidget)
QT_FORWARD_DECLARE_CLASS(QLabel)
QT_FORWARD_DECLARE_CLASS(QTreeWidgetItem)


/**
 * @brief
 *
 */
/*!
 \brief

*/
class SelectionTree : public QWidget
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
    SelectionTree(QWidget *parent = 0);
    /**
     * @brief
     *
     * @param QHash<int
     * @param atomlist
     */
    /*!
     \brief

     \param QHash<int
     \param atomlist
    */
    void showLayers(QHash<int,Atom> *atomlist);
    /**
     * @brief
     *
     * @param Lipidlist
     * @param chainnames
     */
    /*!
     \brief

     \param Lipidlist
     \param chainnames
    */
    void makeParents(QStringList *Lipidlist, QStringList *chainnames);
    /**
     * @brief
     *
     * @param QHash<int
     * @param atomlist
     */
    /*!
     \brief

     \param QHash<int
     \param atomlist
    */
    void fillFirst(QHash<int,Atom> *atomlist);
    TreeCellModell *treeandCell; /**< TODO */ /*!< TODO */

    QComboBox *criteriaselection; /**< TODO */ /*!< TODO */
    QPushButton *makeCriteria; /**< TODO */ /*!< TODO */
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void clear();
    QStringList residues; /**< TODO */ /*!< TODO */

    /**
     * @brief
     *
     * @param method
     */
    /*!
     \brief

     \param method
    */
    void setColors(int method);
    customtree *moleculeTree; /**< TODO */ /*!< TODO */
    QLabel *label; /**< TODO */ /*!< TODO */

    QList<QTreeWidgetItem*> toplist; /**< TODO */ /*!< TODO */
    QHash<int,QTreeWidgetItem*> childlist; /**< TODO */ /*!< TODO */



};

#endif

