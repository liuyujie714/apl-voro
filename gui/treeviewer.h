#ifndef TREEVIEWER_H
#define TREEVIEWER_H

#include<QFrame>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include "coredata/molecule.h"
#include <QTreeWidget>





QT_FORWARD_DECLARE_CLASS(QTreeWidget)
QT_FORWARD_DECLARE_CLASS(QLabel)
QT_FORWARD_DECLARE_CLASS(QAction)

/**
 * @brief
 *
 */
/*!
 \brief

*/
class Treeviewer : public QWidget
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
    Treeviewer(QWidget *parent = 0);

    /**
     * @brief
     *
     * @param atomlist
     */
    /*!
     \brief

     \param atomlist
    */
    void FillTree(std::vector<Molecule> atomlist);
    QTreeWidget *moleculeTree; /**< TODO */ /*!< TODO */

    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void clear();

private:
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void setupTree();

    QLabel *label; /**< TODO */ /*!< TODO */
public slots:

};

#endif


