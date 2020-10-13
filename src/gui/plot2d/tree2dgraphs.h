#ifndef TREE2DGRAPHS_H
#define TREE2DGRAPHS_H
#include <QWidget>
#include <QTreeWidget>
#include <QMouseEvent>

/*!
 \brief

*/
class tree2dgraphs: public QTreeWidget
{
     Q_OBJECT

public:

/*!
 \brief

 \param
*/
        tree2dgraphs(QWidget*);


        /*!
         \brief

         \param event
        */
        void mousePressEvent(QMouseEvent *event);




};

#endif // TREE2DGRAPHS_H
