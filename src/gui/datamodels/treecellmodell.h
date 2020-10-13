#ifndef TREECELLMODELL_H
#define TREECELLMODELL_H
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include <QTreeWidgetItem>
#include "gui/graphicobjects/vcell.h"
#include "coredata/atom.h"
#include "coredata/vt.h"


/**
 * @brief
 *
 */
/*!
 \brief

*/
class TreeCellModell
{
public:
/**
 * @brief
 *
 */
/*!
 \brief

*/
    TreeCellModell();
    /**
     * @brief
     *
     * @param a
     */
    /*!
     \brief

     \param a
    */
    void insertAtom(Atom *a);
    /**
     * @brief
     *
     * @param a
     */
    /*!
     \brief

     \param a
    */
    void insertVCell(Vcell *a);
    /**
     * @brief
     *
     * @param a
     */
    /*!
     \brief

     \param a
    */
    void insertTreeItem(QTreeWidgetItem *a);
    /**
     * @brief
     *
     * @param x
     * @return bool
     */
    /*!
     \brief

     \param x
     \return bool
    */
    bool selectEntry(int x);

    /**
     * @brief
     *
     * @param x
     * @return bool
     */
    /*!
     \brief

     \param x
     \return bool
    */
    bool deSelectEntry(int x);

    /**
     * @brief
     *
     * @param a
     */
    /*!
     \brief

     \param a
    */
    void deleteEntry(int a);
    /**
     * @brief
     *
     * @param a
     * @param item
     * @return bool
     */
    /*!
     \brief

     \param a
     \param item
     \return bool
    */
    bool getTreeItem(int a, QTreeWidgetItem &item);
    /**
     * @brief
     *
     * @param a
     * @return Vcell
     */
    /*!
     \brief

     \param a
     \return Vcell
    */
    Vcell& getVCell(int a);
    /**
     * @brief
     *
     * @param a
     * @return bool
     */
    /*!
     \brief

     \param a
     \return bool
    */
    bool valid(int a);
    /**
     * @brief
     *
     * @return bool
     */
    /*!
     \brief

     \return bool
    */
    bool clear();


    QHash<int,VT> communicator; /**< TODO */ /*!< TODO */
};

#endif // TREECELLMODELL_H
