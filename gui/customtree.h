#ifndef CUSTOMTREE_H
#define CUSTOMTREE_H
#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include <QTreeWidget>
#include <QColorDialog>

/*!
 \brief

*/
class customtree : public QTreeWidget
{
     Q_OBJECT

public:

/*!
 \brief

 \param
*/
        customtree(QWidget*);
        QMenu *menu; /*!< TODO */
        QAction *coloract;/*!< TODO */

        /*!
         \brief

         \param event
        */
        void mousePressEvent(QMouseEvent *event);


        /*!
         \brief

         \param event
        */
        void mouseDoubleClickEvent(QMouseEvent *event);

        /*!
         \brief

         \return QList<QTreeWidgetItem *>
        */
        QList<QTreeWidgetItem*> allitems();
        QStringList residues; /**< TODO */ /*!< TODO */
signals:

    /*!
     \brief

    */
    void showItemMenu();



};

#endif // CUSTOMTREE_H
